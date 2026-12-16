#include "stdafx.h"
#include "Sem.h"
#include "Error.h"

#include <algorithm>
#include <climits>
#include <ostream>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace Sem
{
    constexpr long long Unknown = LLONG_MIN;

    struct Result
    {
        IT::IDDATATYPE type = IT::NONE;
        long long value = Unknown;
    };

    struct Values
    {
        std::vector<long long> known;
        bool continues = true;
    };

    struct State
    {
        LT::LexTable& lex;
        const IT::IdTable& ids;
        std::vector<int> closing;
        std::vector<std::pair<int, std::string>> errors;
    };

    static char token(const State& s, int i) { return s.lex.table[i].lexema[0]; }
    static int index(const State& s, int i) { return s.lex.table[i].idxTI; }

    static std::string name(const State& s, int i)
    {
        if (index(s, i) == TI_NULLIDX)
            return s.lex.table[i].unresolvedName;
        const char* text = s.ids.table[index(s, i)].id;
        return {text, std::find(text, text + ID_MAXSIZE, '\0')};
    }

    static void report(State& s, int i, int code, const std::string& detail = {})
    {
        const auto& item = s.lex.table[i];
        const auto error = Error::geterror(code);
        std::string message = "Ошибка " + std::to_string(code) + ": " + error.message;
        if (!detail.empty())
            message += " (" + detail + ")";
        message += ", строка " + std::to_string(item.sn) + ", позиция " + std::to_string(item.column);
        s.errors.emplace_back(i, message);
    }

    static bool isLibraryName(const std::string& text)
    {
        return text == "str_compare" || text == "str_concat";
    }

    static void declare(State& s, int i)
    {
        const auto& entry = s.ids.table[index(s, i)];
        const auto text = name(s, i);
        if (isLibraryName(text))
        {
            report(s, i, 312, text);
            return;
        }

        for (int j = 0; j < index(s, i); ++j)
        {
            const auto& previous = s.ids.table[j];
            if (previous.idtype != IT::L && previous.scopeId == entry.scopeId &&
                std::strncmp(previous.id, entry.id, ID_MAXSIZE) == 0)
            {
                report(s, i, entry.idtype == IT::F ? 302 : 301, text);
                return;
            }
        }
    }

    static int variable(State& s, int i)
    {
        const int id = index(s, i);
        if (id != TI_NULLIDX && (s.ids.table[id].idtype == IT::V || s.ids.table[id].idtype == IT::P))
            return id;
        report(s, i, 300, name(s, i));
        return TI_NULLIDX;
    }

    static const char* typeName(IT::IDDATATYPE type)
    {
        const char* names[] = {"?", "int8", "int16", "int32", "char", "string", "bool"};
        return names[type];
    }

    static void expect(State& s, int i, int code, IT::IDDATATYPE expected, IT::IDDATATYPE actual)
    {
        if (actual != IT::NONE && expected != actual)
            report(s, i, code, std::string("ожидался ") + typeName(expected) +
                ", получен " + typeName(actual));
    }

    static Result check(State& s, Values& values, int first, int end, IT::IDDATATYPE expected);

    static void checkBlock(State& s, int open, IT::IDDATATYPE returnType, Values& values)
    {
        for (int i = open + 1; i < s.closing[open]; )
        {
            const char kind = token(s, i);
            if (kind == LEX_IF)
            {
                const int conditionEnd = s.closing[i + 1];
                const auto condition = check(s, values, i + 2, conditionEnd, IT::BOOL);
                expect(s, i, 310, IT::BOOL, condition.type);
                const int thenOpen = conditionEnd + 1;
                int next = s.closing[thenOpen] + 1;
                Values yes = values;
                Values no = values;
                checkBlock(s, thenOpen, returnType, yes);

                if (next < s.closing[open] && token(s, next) == LEX_OTHERWISE)
                {
                    const int elseOpen = next + 1;
                    checkBlock(s, elseOpen, returnType, no);
                    next = s.closing[elseOpen] + 1;
                }

                if (condition.type == IT::BOOL && condition.value != Unknown)
                    values = condition.value ? yes : no;
                else if (!yes.continues)
                    values = no;
                else if (!no.continues)
                    values = yes;
                else
                {
                    values = yes;
                    for (std::size_t n = 0; n < values.known.size(); ++n)
                        if (yes.known[n] != no.known[n])
                            values.known[n] = Unknown;
                }
                i = next;
                continue;
            }

            int end = i;
            while (token(s, end) != ';')
                ++end;

            switch (kind)
            {
            case LEX_DECLARE:
            case LEX_ID:
            {
                const int target = kind == LEX_DECLARE ? i + 2 : i;
                if (kind == LEX_DECLARE)
                    declare(s, target);

                if (token(s, target + 1) == '=')
                {
                    const int id = variable(s, target);
                    const auto type = id == TI_NULLIDX ? IT::NONE : s.ids.table[id].iddatatype;
                    const auto result = check(s, values, target + 2, end, type);
                    if (id != TI_NULLIDX)
                    {
                        expect(s, target, 306, type, result.type);
                        if (values.continues)
                            values.known[id] = result.type == type ? result.value : Unknown;
                    }
                }
                else if (kind == LEX_ID)
                    check(s, values, target, end, IT::NONE);
                else if (values.continues && s.ids.table[index(s, target)].iddatatype != IT::STR)
                    values.known[index(s, target)] = 0;
                break;
            }
            case LEX_RETURN:
            {
                const auto result = check(s, values, i + 1, end, returnType);
                expect(s, i, 307, returnType, result.type);
                values.continues = false;
                std::fill(values.known.begin(), values.known.end(), Unknown);
                break;
            }
            case LEX_READ:
            {
                const int id = variable(s, i + 2);
                if (id != TI_NULLIDX)
                    values.known[id] = Unknown;
                break;
            }
            case LEX_PRINT:
                for (int j = i + 2; j < end - 1; j += 2)
                    if (token(s, j) == LEX_ID)
                        variable(s, j);
                break;
            }
            i = end + 1;
        }
    }

    bool Analyze(LEX::LEX& lex, std::ostream& diagnostics)
    {
        State s{lex.lextable, lex.idtable};
        s.closing.resize(s.lex.size);
        std::vector<int> open;
        for (int i = 0; i < s.lex.size; ++i)
        {
            const char ch = token(s, i);
            if (ch == '(' || ch == '[' || ch == '{')
                open.push_back(i);
            else if (ch == ')' || ch == ']' || ch == '}')
            {
                s.closing[open.back()] = i;
                open.pop_back();
            }
        }

        for (int i = 0; i < s.lex.size && token(s, i) == LEX_FUNCTION; )
        {
            const int function = i + 2;
            const int id = index(s, function);
            const auto type = s.ids.table[id].iddatatype;
            const int closeParameters = s.closing[function + 1];
            declare(s, function);

            if (token(s, function) == LEX_MAIN)
                expect(s, function, 311, IT::INT16, type);

            for (int p = function + 4; p < closeParameters; p += 4)
                declare(s, p);

            const int body = closeParameters + 1;
            Values values{std::vector<long long>(s.ids.size, Unknown)};
            checkBlock(s, body, type, values);
            i = s.closing[body] + 1;
        }

        if (s.errors.empty())
            return true;

        std::sort(s.errors.begin(), s.errors.end());
        for (std::size_t i = 0; i < s.errors.size() && i < 20; ++i)
            diagnostics << s.errors[i].second << '\n';
        diagnostics << "Семантический анализ обнаружил ошибок: " << s.errors.size() << '\n';
        if (s.errors.size() > 20)
            diagnostics << "Показаны первые 20 ошибок.\n";
        return false;
    }


    static int width(IT::IDDATATYPE type)
    {
        switch (type)
        {
        case IT::INT8:  return 8;
        case IT::INT16: return 16;
        case IT::INT32: return 32;
        default:        return 0;
        }
    }

    static Result number(State& s, int i, IT::IDDATATYPE type, long long value)
    {
        const long long limit = 1LL << (width(type) - 1);
        if (value >= -limit && value < limit)
            return {type, value};
        report(s, i, 309, std::to_string(value) + " для " + typeName(type));
        return {};
    }

    static int priority(LT::Operator op)
    {
        switch (op)
        {
        case LT::Operator::Or: return 1;
        case LT::Operator::And: return 2;
        case LT::Operator::Less: case LT::Operator::LessEqual:
        case LT::Operator::Greater: case LT::Operator::GreaterEqual:
        case LT::Operator::Equal: case LT::Operator::NotEqual: return 3;
        case LT::Operator::ShiftLeft: case LT::Operator::ShiftRight: return 4;
        case LT::Operator::Add: case LT::Operator::Subtract: return 5;
        case LT::Operator::Multiply: case LT::Operator::Divide: return 6;
        default: return 0;
        }
    }

    static IT::IDDATATYPE integerType(const State& s, int begin, int end)
    {
        if (token(s, begin) == LEX_NOT)
            return IT::NONE;
        IT::IDDATATYPE type = IT::NONE;

        for (int i = begin; i < end; ++i)
        {
            const int p = priority(s.lex.table[i].operation);
            if (p && p <= 3)
                return IT::NONE;

            if (token(s, i) == '(')
            {
                if (type == IT::NONE)
                    type = integerType(s, i + 1, s.closing[i]);
                i = s.closing[i];
            }
            else if (token(s, i) == LEX_ID)
            {
                const int id = index(s, i);
                if (type == IT::NONE && id != TI_NULLIDX && width(s.ids.table[id].iddatatype))
                    type = s.ids.table[id].iddatatype;
                if (i + 1 < end && token(s, i + 1) == '(')
                    i = s.closing[i + 1];
            }
        }
        return type;
    }

    static Result expression(State& s, const Values& values, int first, int end, IT::IDDATATYPE expected);

    static Result call(State& s, const Values& values, int first, int end)
    {
        const int id = index(s, first);
        bool valid = id != TI_NULLIDX && s.ids.table[id].idtype == IT::F;
        const bool hasFunction = valid;
        std::vector<IT::IDDATATYPE> params;

        if (id == TI_NULLIDX)
            report(s, first, 313, name(s, first));
        else if (!hasFunction)
            report(s, first, 314, name(s, first));
        else if (isLibraryName(name(s, first)))
            params = {IT::STR, IT::STR};
        else
        {
            const int header = s.ids.table[id].idxfirstLE;
            for (int i = header + 4; i < s.closing[header + 1]; i += 4)
                params.push_back(s.ids.table[index(s, i)].iddatatype);
        }
        std::size_t count = 0;
        for (int start = first + 2; start < end - 1; ++count)
        {
            int stop = start;
            while (stop < end - 1 && token(s, stop) != ',')
            {
                if (token(s, stop) == '(')
                    stop = s.closing[stop];
                ++stop;
            }
            const auto type = count < params.size() ? params[count] : IT::NONE;
            const auto arg = expression(s, values, start, stop, type);
            if (type != IT::NONE && arg.type != type)
            {
                expect(s, start, 305, type, arg.type);
                valid = false;
            }
            start = stop + 1;
        }
        if (hasFunction && count != params.size())
        {
            report(s, first, 304, name(s, first) + ": ожидалось " +
                std::to_string(params.size()) + ", получено " + std::to_string(count));
            valid = false;
        }
        return valid ? Result{s.ids.table[id].iddatatype, Unknown} : Result{};
    }

    static Result apply(State& s, int i, Result left, Result right)
    {
        const auto op = s.lex.table[i].operation;
        const int p = priority(op);
        if (left.type == IT::NONE || right.type == IT::NONE)
            return {};
        if (left.type != right.type || (p <= 2 && left.type != IT::BOOL) ||
            (p >= 4 && !width(left.type)))
        {
            report(s, i, 303, std::string(typeName(left.type)) + " и " + typeName(right.type));
            return {};
        }
        if (op == LT::Operator::Divide && right.value == 0)
        {
            report(s, i, 308);
            return {};
        }

        const auto type = p >= 4 ? left.type : IT::BOOL;
        if (left.value == Unknown || right.value == Unknown)
            return {type, Unknown};

        const long long a = left.value;
        const long long b = right.value;
        switch (op)
        {
        case LT::Operator::Add:      return number(s, i, type, a + b);
        case LT::Operator::Subtract: return number(s, i, type, a - b);
        case LT::Operator::Multiply: return number(s, i, type, a * b);
        case LT::Operator::Divide:   return number(s, i, type, a / b);
        case LT::Operator::ShiftLeft:
        case LT::Operator::ShiftRight:
            if (b < 0 || b >= width(type))
                return {type, Unknown};
            return number(s, i, type, op == LT::Operator::ShiftLeft ? a * (1LL << b) : a / (1LL << b));
        case LT::Operator::Equal:        return {type, a == b};
        case LT::Operator::NotEqual:     return {type, a != b};
        case LT::Operator::Less:         return {type, a < b};
        case LT::Operator::LessEqual:    return {type, a <= b};
        case LT::Operator::Greater:      return {type, a > b};
        case LT::Operator::GreaterEqual: return {type, a >= b};
        case LT::Operator::And:          return {type, a && b};
        case LT::Operator::Or:           return {type, a || b};
        default:                         return {type, Unknown};
        }
    }

    static Result expression(State& s, const Values& values, int first, int end, IT::IDDATATYPE expected)
    {
        if (token(s, first) == '(' && s.closing[first] == end - 1)
            return expression(s, values, first + 1, end - 1, expected);

        int divider = -1;
        int lowest = 7;
        for (int i = first; i < end; ++i)
        {
            if (token(s, i) == '(')
            {
                i = s.closing[i];
                continue;
            }
            const int p = priority(s.lex.table[i].operation);
            if (p && p <= lowest)
            {
                divider = i;
                lowest = p;
            }
        }

        if (divider >= 0)
        {
            auto type = lowest <= 2 ? IT::BOOL : integerType(s, first, divider);
            if (type == IT::NONE)
                type = integerType(s, divider + 1, end);
            if (type == IT::NONE && lowest >= 4)
                type = expected;

            const auto left = expression(s, values, first, divider, type);
            const auto right = expression(s, values, divider + 1, end, type);
            return apply(s, divider, left, right);
        }

        switch (token(s, first))
        {
        case LEX_NOT:
        {
            auto arg = expression(s, values, first + 1, end, IT::BOOL);
            expect(s, first, 303, IT::BOOL, arg.type);
            if (arg.type != IT::BOOL)
                return {};
            if (arg.value != Unknown)
                arg.value = !arg.value;
            return arg;
        }
        case LEX_ID:
        {
            if (first + 1 < end && token(s, first + 1) == '(')
                return call(s, values, first, end);
            const int id = variable(s, first);
            if (id == TI_NULLIDX)
                return {};
            return {s.ids.table[id].iddatatype, values.known[id]};
        }
        default:
        {
            const auto& item = s.ids.table[index(s, first)];
            if (width(item.iddatatype))
            {
                const auto type = width(expected) ? expected : IT::INT32;
                s.lex.table[first].datatype = type;
                return number(s, first, type, item.value.vint);
            }
            if (item.iddatatype == IT::BOOL)
                return {IT::BOOL, item.value.vbool};
            if (item.iddatatype == IT::CHAR)
                return {IT::CHAR, item.value.vchar};
            return {item.iddatatype, Unknown};
        }
        }
    }

    static Result check(State& s, Values& values, int first, int end, IT::IDDATATYPE expected)
    {
        for (int i = first; i + 1 < end; ++i)
            if (token(s, i) == LEX_ID && token(s, i + 1) == '(')
            {
                std::fill(values.known.begin(), values.known.end(), Unknown);
                break;
            }
        return expression(s, values, first, end, expected);
    }
}
