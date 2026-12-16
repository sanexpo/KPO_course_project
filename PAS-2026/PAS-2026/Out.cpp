#include "stdafx.h"
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#include <windows.h>
#undef IN
#undef OUT
#include "Out.h"
#include <fstream>
#include <string>

namespace Out
{
    void writeout(wchar_t outfile[], const In::IN& in)
    {
        char filename[1024];
        wcstombs(filename, outfile, sizeof(filename));

        std::ofstream fout(filename, std::ios::binary);
        if (!fout.is_open())
            return;

        std::string utf8;
        if (in.size > 0)
        {
            int wlen = MultiByteToWideChar(1251, 0, (const char*)in.text, in.size, NULL, 0);
            std::wstring wide(wlen, L'\0');
            MultiByteToWideChar(1251, 0, (const char*)in.text, in.size, &wide[0], wlen);

            int ulen = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), wlen, NULL, 0, NULL, NULL);
            utf8.resize(ulen);
            WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), wlen, &utf8[0], ulen, NULL, NULL);
        }

        auto output = utf8.begin();
        bool atLineStart = true;
        for (char ch : utf8)
        {
            const bool isLineBreak = ch == '\n';
            if (!isLineBreak || !atLineStart)
                *output++ = isLineBreak ? '|' : ch;
            atLineStart = isLineBreak;
        }
        utf8.erase(output, utf8.end());
        fout.write(utf8.data(), utf8.size());
        fout.close();
    }

    void writeouterror(wchar_t outfile[], Error::ERROR error)
    {
        char filename[1024];
        wcstombs(filename, outfile, sizeof(filename));

        std::ofstream fout(filename, std::ios::binary);
        if (!fout.is_open())
            return;

        if (error.inext.line >= 0)
            fout << "Ошибка в строке " << error.inext.line
            << ", позиция " << error.inext.col << std::endl;
        else
            fout << "Ошибка: " << error.message << std::endl;

        fout.close();
    }
};
