#include "stdafx.h"
#include "In.h"
#include "Error.h"
#include <fstream>
#include <memory>
#include <string>

namespace In
{
    static bool isPrintable(unsigned char ch)
    {
        return (ch >= 0x20 && ch <= 0x7e) || (ch >= 0x80 && ch != 0x98) || ch == '\t';
    }

    static void put(IN& in, int& pos, unsigned char c, int line, int col)
    {
        if (pos >= IN_MAX_LEN_TEXT - 1)
            throw ERROR_THROW(114);
        in.text[pos++] = c;
        in.positions.push_back({ line, col });
    }

    IN getin(wchar_t infile[])
    {
        std::ifstream fin(infile, std::ios::binary);
        if (!fin.is_open())
            throw ERROR_THROW(110);

        std::unique_ptr<unsigned char[]> text(new unsigned char[IN_MAX_LEN_TEXT]);
        IN in = { 0, 0, 0, text.get(), IN_CODE_TABLE };
        for (int c = 'A'; c <= 'Z'; ++c)
            in.code[c] = IN::T;
        for (unsigned char c : std::string("_[]<>!\""))
            in.code[c] = IN::T;

        int line = 1, col = 1, pos = 0;
        int litLine = 0, litCol = 0;
        unsigned char quote = 0;
        bool escaped = false;
        bool comment = false;
        char ch;

        while (fin.get(ch))
        {
            unsigned char uch = (unsigned char)ch;
            if (uch == '\r')
            {
                if (fin.peek() == '\n')
                {
                    ++in.ignor;
                    continue;
                }
                uch = '\n';
            }

            if (uch == IN_CODE_ENDL)
            {
                if (quote)
                    throw ERROR_THROW_IN(113, litLine, litCol);

                if (pos > 0 && in.text[pos - 1] == ' ')
                {
                    --pos;
                    in.positions.pop_back();
                    ++in.ignor;
                }
                put(in, pos, '\n', line, col);
                comment = false;
            }
            else if (comment || quote)
            {
                if (!isPrintable(uch))
                    throw ERROR_THROW_IN(111, line, col);
                if (comment)
                    ++in.ignor;
                else
                {
                    put(in, pos, uch, line, col);
                    if (escaped)
                        escaped = false;
                    else if (uch == '\\')
                        escaped = true;
                    else if (uch == quote)
                        quote = 0;
                }
            }
            else if (uch == '/' && fin.peek() == '/')
            {
                comment = true;
                ++in.ignor;
            }
            else
            {
                const int value = uch >= 0x80 ? IN::F : in.code[uch];
                switch (value)
                {
                case IN::F:
                    throw ERROR_THROW_IN(111, line, col);
                case IN::I:
                    ++in.ignor;
                    break;
                case IN::T:
                default:
                {
                    const unsigned char c = value == IN::T ? uch : static_cast<unsigned char>(value);
                    if (c == ' ' && (pos == 0 || in.text[pos - 1] == ' ' || in.text[pos - 1] == '\n'))
                        ++in.ignor;
                    else
                    {
                        put(in, pos, c, line, col);
                        if (c == '\'' || c == '"')
                        {
                            quote = c;
                            litLine = line;
                            litCol = col;
                        }
                    }
                    break;
                }
                }
            }

            if (uch == IN_CODE_ENDL)
            {
                ++line;
                col = 1;
                ++in.lines;
            }
            else
                ++col;
        }

        if (fin.bad())
            throw ERROR_THROW(110);
        if (quote)
            throw ERROR_THROW_IN(113, litLine, litCol);
        if (pos > 0 && in.text[pos - 1] == ' ')
        {
            --pos;
            in.positions.pop_back();
            ++in.ignor;
        }

        in.text[pos] = '\0';
        in.size = pos;
        text.release();
        return in;
    }
};
