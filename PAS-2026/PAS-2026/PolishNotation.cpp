#include "stdafx.h"
#include "PolishNotation.h"
#include <ostream>
#include <stack>

static int getPriority(LT::Operator op)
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
    case LT::Operator::Not: return 7;
    default: return 0;
    }
}

static void printLexeme(const LT::Entry& entry, std::ostream& out)
{
    static const char* const signs[] = {
        "", "=", "+", "-", "*", "/", "shl", "shr",
        "<", ">", "==", "!=", "<=", ">=", "and", "or", "not"
    };

    if (entry.lexema[0] == LEX_AT)
        out << '@' << entry.arity;
    else if (entry.operation != LT::Operator::None)
        out << signs[static_cast<int>(entry.operation)];
    else
        out << entry.lexema[0];
    out << ' ';
}

bool PolishNotation(int first, int end, LT::LexTable& lextable, const IT::IdTable& idtable, std::ostream& out)
{
    if (first < 0 || first >= end || end > lextable.size)
        return false;

    std::stack<LT::Entry> operators;
    std::vector<LT::Entry> postfix;

    for (int i = first; i < end; ++i)
    {
        LT::Entry cur = lextable.table[i];
        const char code = cur.lexema[0];

        switch (code)
        {
        case LEX_ID:
        case LEX_LITERAL:
            if (code == LEX_ID && i + 1 < end &&
                lextable.table[i + 1].lexema[0] == LEX_LEFTHESIS)
            {
                if (cur.idxTI < 0 || cur.idxTI >= idtable.size ||
                    idtable.table[cur.idxTI].idtype != IT::F)
                    return false;
                operators.push(cur);
            }
            else
                postfix.push_back(cur);
            break;

        case LEX_LEFTHESIS:
            if (!operators.empty() && operators.top().lexema[0] == LEX_ID)
                cur.arity = 1;
            operators.push(cur);
            break;

        case LEX_COMMA:
        case LEX_RiGHTHESIS:
            while (!operators.empty() && getPriority(operators.top().operation) > 0)
            {
                postfix.push_back(operators.top());
                operators.pop();
            }
            if (operators.empty() || operators.top().lexema[0] != LEX_LEFTHESIS)
                return false;

            if (code == LEX_COMMA)
            {
                if (operators.top().arity == 0)
                    return false;
                ++operators.top().arity;
            }
            else
            {
                const int arity = operators.top().arity;
                operators.pop();
                if (arity > 0)
                {
                    cur.lexema[0] = LEX_AT;
                    cur.arity = lextable.table[i - 1].lexema[0] == LEX_LEFTHESIS ? 0 : arity;
                    postfix.push_back(cur);
                    postfix.push_back(operators.top());
                    operators.pop();
                }
            }
            break;

        case LEX_NOT:
            operators.push(cur);
            break;

        default:
        {
            const int priority = getPriority(cur.operation);
            if (priority == 0)
                return false;
            while (!operators.empty() && getPriority(operators.top().operation) >= priority)
            {
                postfix.push_back(operators.top());
                operators.pop();
            }
            operators.push(cur);
            break;
        }
        }
    }

    while (!operators.empty())
    {
        if (getPriority(operators.top().operation) == 0)
            return false;
        postfix.push_back(operators.top());
        operators.pop();
    }

    if (postfix.size() > static_cast<std::size_t>(end - first))
        return false;

    int position = first;
    for (const auto& entry : postfix)
    {
        lextable.table[position++] = entry;
        printLexeme(entry, out);
    }
    for (; position < end; ++position)
    {
        auto& entry = lextable.table[position];
        LT::Entry filler{};
        filler.lexema[0] = LEX_FILL;
        filler.sn = entry.sn;
        filler.column = entry.column;
        filler.idxTI = LT_TI_NULLIDX;
        entry = filler;
    }
    out << '\n';
    return true;
}

std::vector<Expression> FindExpressions(const LT::LexTable& lextable)
{
    std::vector<Expression> expressions;

    for (int i = 0; i + 1 < lextable.size; ++i)
    {
        const char code = lextable.table[i].lexema[0];
        const char previous = i > 0 ? lextable.table[i - 1].lexema[0] : '\0';
        const bool call = code == LEX_ID && lextable.table[i + 1].lexema[0] == LEX_LEFTHESIS &&
            (previous == LEX_LEFTBRACE || previous == LEX_BRACELET || previous == LEX_SEMICOLON);
        const bool condition = code == LEX_IF;
        if (!condition && !call && code != LEX_ASSIGN && code != LEX_RETURN)
            continue;

        int first = i + 1;
        if (condition)
            ++first;
        else if (call)
            first = i;

        int depth = 0;
        int end = first;
        for (; end < lextable.size; ++end)
        {
            const char current = lextable.table[end].lexema[0];
            if (current == LEX_SEMICOLON || (condition && depth == 0 && current == LEX_RiGHTHESIS))
                break;
            if (current == LEX_LEFTHESIS)
                ++depth;
            else if (current == LEX_RiGHTHESIS)
                --depth;
        }

        if (end < lextable.size)
            expressions.push_back({first, end});
        i = end;
    }
    return expressions;
}

void PrintLexTable(const LT::LexTable& lextable, std::ostream& out)
{
    int line = -1;
    for (int i = 0; i < lextable.size && lextable.table[i].lexema[0] != '$'; ++i)
    {
        const auto& entry = lextable.table[i];
        if (entry.sn != line)
        {
            line = entry.sn;
            out << '\n' << line << ' ';
        }
        printLexeme(entry, out);
    }
    out << '\n';
}
