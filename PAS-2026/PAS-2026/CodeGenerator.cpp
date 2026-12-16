#include "stdafx.h"
#include "CodeGenerator.h"
#include "Error.h"
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace Gen
{
    using IT::IDDATATYPE;
    using LT::Operator;

    static int sizeOf(IDDATATYPE type)
    {
        switch (type)
        {
        case IT::INT8: case IT::CHAR: case IT::BOOL: return 1;
        case IT::INT16: return 2;
        case IT::STR: return TI_STR_MAXSIZE + 1;
        default: return 4;
        }
    }

    class Generator
    {
        const LT::LexTable& lex;
        const IT::IdTable& ids;
        std::vector<int> ends;
        std::vector<int> slots;
        std::vector<int> strings;
        int labelNumber = 0;
        int function = -1;
        std::ostringstream out;

        char token(int i) const { return lex.table[i].lexema[0]; }

        std::string symbol(const char* prefix, int i)
        {
            return prefix + std::to_string(i);
        }

        std::string address(int offset)
        {
            return "[ebp" + std::string(offset > 0 ? "+" : "") + std::to_string(offset) + "]";
        }

        void stringConstant(const char* text, unsigned length)
        {
            const unsigned bytesPerLine = 48;
            bool quoted = false;
            out << "BYTE ";

            for (unsigned i = 0; i < length; ++i)
            {
                if (i > 0 && i % bytesPerLine == 0)
                {
                    if (quoted) out << '"';
                    out << "\n                    BYTE ";
                    quoted = false;
                }
                else if (i > 0 && !quoted)
                    out << ',';

                const auto byte = static_cast<unsigned char>(text[i]);
                if (byte < ' ' || byte == 127)
                {
                    if (quoted) out << "\",";
                    out << static_cast<unsigned>(byte);
                    quoted = false;
                }
                else
                {
                    if (!quoted) out << '"';
                    if (byte == '"') out << '"';
                    out << text[i];
                    quoted = true;
                }
            }

            if (quoted) out << '"';
            if (length > 0) out << ',';
            out << "0\n";
        }

        void constants()
        {
            out << ".const\n";
            for (int i = 0; i < ids.size; ++i)
            {
                const auto& id = ids.table[i];
                if (id.idtype != IT::L)
                    continue;

                out << std::left << std::setw(20) << symbol("pas_literal_", i);
                switch (id.iddatatype)
                {
                case IT::STR:
                    stringConstant(id.value.vstr.str, id.value.vstr.len);
                    break;
                case IT::CHAR: out << "BYTE " << static_cast<unsigned>(id.value.vchar) << '\n'; break;
                case IT::BOOL: out << "BYTE " << id.value.vbool << '\n'; break;
                default: out << "SDWORD " << id.value.vint << '\n'; break;
                }
            }
        }

        void load(int i)
        {
            const auto& id = ids.table[i];
            const bool literal = id.idtype == IT::L;
            const auto source = literal ? symbol("pas_literal_", i) : address(slots[i]);
            if (id.iddatatype == IT::STR)
            {
                if (literal)
                    out << "          push OFFSET " << source << '\n';
                else
                    out << "          lea eax, " << source << "\n          push eax\n";
            }
            else if (id.iddatatype == IT::INT8 || id.iddatatype == IT::INT16)
            {
                out << "          movsx eax, " << (id.iddatatype == IT::INT8 ? "BYTE" : "WORD") << " PTR " << source << "\n          push eax\n";
            }
            else if (id.iddatatype == IT::CHAR || id.iddatatype == IT::BOOL)
                out << "          movzx eax, BYTE PTR " << source << "\n          push eax\n";
            else
                out << "          push DWORD PTR " << source << '\n';
        }

        void store(int id)
        {
            const auto type = ids.table[id].iddatatype;
            const auto dest = address(slots[id]);
            if (type == IT::STR)
                out << "          lea ecx, " << dest << "\n          push ecx\n          call pas_copy\n";
            else
            {
                out << "          pop eax\n";
                switch (sizeOf(type))
                {
                case 1: out << "          mov BYTE PTR " << dest << ", al\n"; break;
                case 2: out << "          mov WORD PTR " << dest << ", ax\n"; break;
                default: out << "          mov DWORD PTR " << dest << ", eax\n"; break;
                }
            }
        }

        void range(IDDATATYPE type)
        {
            if (type == IT::INT8)
                out << "          cmp eax, -128\n          jl pas_overflow\n          cmp eax, 127\n          jg pas_overflow\n";
            if (type == IT::INT16)
                out << "          cmp eax, -32768\n          jl pas_overflow\n          cmp eax, 32767\n          jg pas_overflow\n";
        }

        IDDATATYPE binary(Operator op, IDDATATYPE type)
        {
            const char* jump = nullptr;
            switch (op)
            {
            case Operator::Less: jump = "jl"; break;
            case Operator::LessEqual: jump = "jle"; break;
            case Operator::Greater: jump = "jg"; break;
            case Operator::GreaterEqual: jump = "jge"; break;
            case Operator::Equal: jump = "je"; break;
            case Operator::NotEqual: jump = "jnz"; break;
            default: break;
            }
            out << "          pop ecx\n          pop eax\n";
            if (jump)
            {
                if (type == IT::STR)
                    out << "          push ecx\n          push eax\n          call pas_str_compare\n          cmp eax, 0\n";
                else
                    out << "          cmp eax, ecx\n";
                const int number = ++labelNumber;
                const auto trueLabel = symbol("pas_cmp_true_", number);
                const auto endLabel = symbol("pas_cmp_end_", number);

                out << "          " << jump << ' ' << trueLabel << '\n'
                    << "          mov eax, 0\n          jmp " << endLabel << '\n'
                    << trueLabel << ":\n          mov eax, 1\n"
                    << endLabel << ":\n";
                return IT::BOOL;
            }

            switch (op)
            {
            case Operator::And: out << "          and eax, ecx\n"; return IT::BOOL;
            case Operator::Or: out << "          or eax, ecx\n"; return IT::BOOL;
            case Operator::Add: out << "          add eax, ecx\n          jo pas_overflow\n"; break;
            case Operator::Subtract: out << "          sub eax, ecx\n          jo pas_overflow\n"; break;
            case Operator::Multiply: out << "          imul eax, ecx\n          jo pas_overflow\n"; break;
            case Operator::Divide:
            {
                const auto divideLabel = symbol("pas_divide_", ++labelNumber);
                out << "          test ecx, ecx\n          jz pas_div_zero\n"
                    << "          cmp eax, 80000000h\n          jne " << divideLabel << '\n'
                    << "          cmp ecx, -1\n          je pas_overflow\n"
                    << divideLabel << ":\n          cdq\n          idiv ecx\n";
                break;
            }
            case Operator::ShiftLeft:
                out << "          cmp ecx, " << sizeOf(type) * 8 << "\n          jae pas_bad_shift\n"
                    << "          mov edx, eax\n          shl eax, cl\n          push eax\n          sar eax, cl\n"
                    << "          cmp eax, edx\n          pop eax\n          jne pas_overflow\n";
                break;
            case Operator::ShiftRight:
            {
                const auto shiftLabel = symbol("pas_shift_right_", ++labelNumber);
                out << "          cmp ecx, " << sizeOf(type) * 8 << "\n          jae pas_bad_shift\n"
                    << "          test eax, eax\n          jns " << shiftLabel << '\n'
                    << "          mov edx, 1\n          shl edx, cl\n          dec edx\n          add eax, edx\n"
                    << shiftLabel << ":\n          sar eax, cl\n";
                break;
            }
            default: throw ERROR_THROW(700);
            }
            range(type);
            return type;
        }

        void call(int i, int id)
        {
            const int count = lex.table[i].arity;
            for (int a = 0; a < count / 2; ++a)
            {
                const int left = 4 * a;
                const int right = 4 * (count - a - 1);
                out << "          mov eax, [esp+" << left << "]\n"
                    << "          mov edx, [esp+" << right << "]\n"
                    << "          mov [esp+" << left << "], edx\n"
                    << "          mov [esp+" << right << "], eax\n";
            }

            const auto& entry = ids.table[id];
            if (entry.iddatatype == IT::STR)
                out << "          lea eax, " << address(strings[i]) << "\n          push eax\n";
            if (std::strncmp(entry.id, "str_compare", ID_MAXSIZE) == 0)
                out << "          call pas_str_compare\n";
            else if (std::strncmp(entry.id, "str_concat", ID_MAXSIZE) == 0)
                out << "          call pas_concat\n";
            else
                out << "          call " << symbol("pas_function_", id) << '\n';
        }

        void expression(int first)
        {
            std::vector<IDDATATYPE> types;
            const int end = ends[first];
            if (end <= first)
                throw ERROR_THROW_IN(700, lex.table[first].sn, lex.table[first].column);

            for (int i = first; i < end; ++i)
            {
                const auto& word = lex.table[i];
                switch (token(i))
                {
                case LEX_FILL:
                    continue;
                case LEX_ID:
                case LEX_LITERAL:
                    load(word.idxTI);
                    types.push_back(word.datatype == IT::NONE ? ids.table[word.idxTI].iddatatype : word.datatype);
                    break;
                case LEX_AT:
                {
                    const int marker = i++;
                    const int callee = lex.table[i].idxTI;
                    call(marker, callee);
                    types.resize(types.size() - word.arity);
                    types.push_back(ids.table[callee].iddatatype);
                    out << "          push eax\n";
                    break;
                }
                case LEX_NOT:
                    out << "          pop eax\n          xor eax, 1\n          push eax\n";
                    break;
                default:
                    types.pop_back();
                    types.back() = binary(word.operation, types.back());
                    out << "          push eax\n";
                    break;
                }
            }
        }

        int block(int i)
        {
            while (token(i) != LEX_BRACELET)
            {
                if (token(i) == LEX_IF)
                {
                    const auto alternate = symbol("pas_else_", ++labelNumber);
                    const auto finish = symbol("pas_end_", labelNumber);
                    expression(i + 2);
                    out << "          pop eax\n          test eax, eax\n          jz " << alternate << '\n';
                    i = block(ends[i + 2] + 2);
                    if (token(i) == LEX_OTHERWISE)
                    {
                        out << "          jmp " << finish << '\n' << alternate << ":\n";
                        i = block(i + 2);
                        out << finish << ":\n";
                    }
                    else
                        out << alternate << ":\n";
                    continue;
                }

                int end = i;
                while (token(end) != LEX_SEMICOLON)
                    ++end;

                if (ends[i] == end)
                {
                    expression(i);
                    out << "          add esp, 4\n";
                }
                else if (token(i) == LEX_RETURN)
                {
                    expression(i + 1);
                    if (ids.table[function].iddatatype == IT::STR)
                        out << "          push DWORD PTR [ebp+8]\n          call pas_copy\n";
                    else
                        out << "          pop eax\n";
                    out << "          jmp " << symbol("pas_return_", function) << '\n';
                }
                else if (token(i) == LEX_PRINT)
                {
                    for (int j = i + 2; j < end - 1; j += 2)
                    {
                        const int id = lex.table[j].idxTI;
                        load(id);
                        out << "          push " << ids.table[id].iddatatype << "\n          call pas_print\n";
                    }
                }
                else if (token(i) == LEX_READ)
                {
                    const int id = lex.table[i + 2].idxTI;
                    out << "          lea eax, " << address(slots[id]) << "\n          push eax\n"
                        << "          push " << ids.table[id].iddatatype << "\n          call pas_read\n";
                }
                else
                {
                    const int target = token(i) == LEX_DECLARE ? i + 2 : i;
                    if (token(target + 1) == LEX_ASSIGN)
                    {
                        expression(target + 2);
                        store(lex.table[target].idxTI);
                    }
                }
                i = end + 1;
            }
            return i + 1;
        }

        int procedure(int first)
        {
            function = lex.table[first + 2].idxTI;
            int open = first + 4;
            while (token(open) != LEX_LEFTBRACE)
                ++open;
            int end = open + 1;
            int depth = 1;
            for (; depth > 0; ++end)
            {
                if (token(end) == LEX_LEFTBRACE) ++depth;
                if (token(end) == LEX_BRACELET) --depth;
            }

            int frame = 0;
            for (int i = 0; i < ids.size; ++i)
            {
                if (ids.table[i].scopeId == function)
                {
                    frame += ids.table[i].iddatatype == IT::STR ? TI_STR_MAXSIZE + 1 : 4;
                    slots[i] = -frame;
                }
            }
            for (int i = open + 1; i < end; ++i)
            {
                if (token(i) == LEX_AT && ids.table[lex.table[i + 1].idxTI].iddatatype == IT::STR)
                {
                    frame += TI_STR_MAXSIZE + 1;
                    strings[i] = -frame;
                }
            }

            out << symbol("pas_function_", function) << ":\n          push ebp\n          mov ebp, esp\n";
            if (frame)
            {
                const auto initLabel = symbol("pas_init_locals_", function);
                out << "          mov ecx, " << frame / 4 << '\n'
                    << initLabel << ":\n          push 0\n          loop " << initLabel << '\n';
            }

            int offset = ids.table[function].iddatatype == IT::STR ? 12 : 8;
            for (int p = first + 6; p < open; p += 4)
            {
                const int id = lex.table[p].idxTI;
                out << "          push DWORD PTR " << address(offset) << '\n';
                store(id);
                offset += 4;
            }

            block(open + 1);
            out << symbol("pas_return_", function) << ":\n          mov esp, ebp\n          pop ebp\n          ret "
                << offset - 8 << "\n\n";
            return end;
        }

    public:
        Generator(const LT::LexTable& lex, const IT::IdTable& ids, const std::vector<Expression>& expressions) : lex(lex), ids(ids), ends(lex.size, -1), slots(ids.size), strings(lex.size)
        {
            for (const auto& expression : expressions)
                ends[expression.first] = expression.end;
        }

        std::string generate()
        {
            out << ".586\n.model flat, stdcall\n"
                << "pas_init            PROTO\n"
                << "pas_print           PROTO :DWORD, :DWORD\npas_read            PROTO :DWORD, :DWORD\n"
                << "pas_copy            PROTO :DWORD, :DWORD\npas_concat          PROTO :DWORD, :DWORD, :DWORD\n"
                << "pas_str_compare     PROTO :DWORD, :DWORD\npas_fail            PROTO :DWORD\n\n";
            constants();
            out << "\n.code\n";
            int main = -1;
            for (int i = 0; token(i) == LEX_FUNCTION; )
            {
                if (token(i + 2) == LEX_MAIN)
                    main = lex.table[i + 2].idxTI;
                i = procedure(i);
            }
            if (main == -1)
                throw ERROR_THROW(700);

            out << "pas_div_zero:\n          push 1\n          call pas_fail\n"
                << "pas_overflow:\n          push 2\n          call pas_fail\n"
                << "pas_bad_shift:\n          push 3\n          call pas_fail\n"
                << "PUBLIC pas_start\n"
                << "pas_start PROC\n"
                << "          call pas_init\n"
                << "          call " << symbol("pas_function_", main) << '\n'
                << "          ret\n"
                << "pas_start ENDP\n"
                << "END\n";
            return out.str();
        }
    };

    void Generate(const LT::LexTable& lex, const IT::IdTable& ids, const std::vector<Expression>& expressions, const wchar_t* path)
    {
        const auto text = Generator(lex, ids, expressions).generate();
        std::ofstream file(path);
        if (!file)
            throw ERROR_THROW(701);
        file << text;
        file.close();
        if (!file)
            throw ERROR_THROW(701);
    }
}
