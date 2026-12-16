#include "stdafx.h"
#include "Log.h"
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <iostream>
#include <string>
#include <iomanip>
#include <cstring>
namespace Log
{
    LOG getlog(wchar_t logfile[])
    {
        LOG log;
        wcscpy_s(log.logfile, PARM_MAX_SIZE, logfile);

        char filename[1024];
        wcstombs(filename, logfile, sizeof(filename));

        log.stream = new std::ofstream(filename);
        if (!log.stream->is_open())
        {
            delete log.stream;
            log.stream = NULL;
            throw ERROR_THROW(112);
        }
        return log;
    }

    void WriteLine(LOG log, char* c, ...)
    {
        if (log.stream == NULL || !log.stream->is_open()) return;

        std::string result;
        va_list args;
        va_start(args, c);
        char* cur = c;
        while (cur != NULL && cur[0] != '\0')
        {
            result += cur;
            cur = va_arg(args, char*);
        }
        va_end(args);
        (*log.stream) << result << std::endl;
    }

    void WriteLine(LOG log, wchar_t* c, ...)
    {
        if (log.stream == NULL || !log.stream->is_open()) return;

        std::wstring wresult;
        va_list args;
        va_start(args, c);
        wchar_t* cur = c;
        while (cur != NULL && cur[0] != L'\0')
        {
            wresult += cur;
            cur = va_arg(args, wchar_t*);
        }
        va_end(args);

        char buf[2048];
        wcstombs(buf, wresult.c_str(), sizeof(buf));
        (*log.stream) << buf << std::endl;
    }

    void WriteLog(LOG log)
    {
        if (log.stream == NULL || !log.stream->is_open()) return;

        time_t now = time(NULL);
        tm t;
        localtime_s(&t, &now);
        char buf[64];
        strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &t);

        (*log.stream) << "---- Протокол ------ " << buf << " -----------------" << std::endl;
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (log.stream == NULL || !log.stream->is_open()) return;

        char in[1024], out[1024], logf[1024];
        wcstombs(in, parm.in, sizeof(in));
        wcstombs(out, parm.out, sizeof(out));
        wcstombs(logf, parm.log, sizeof(logf));

        (*log.stream) << "---- Параметры ------" << std::endl;
        (*log.stream) << "-log: " << logf << std::endl;
        (*log.stream) << "-out: " << out << std::endl;
        (*log.stream) << "-in: " << in << std::endl;
    }

    void WriteIn(LOG log, const In::IN& in)
    {
        if (log.stream == NULL || !log.stream->is_open()) return;

        (*log.stream) << "---- Исходные данные ------" << std::endl;
        (*log.stream) << "Количество символов: " << in.size << std::endl;
        (*log.stream) << "Проигнорировано    : " << in.ignor << std::endl;
        (*log.stream) << "Количество строк    : " << in.lines << std::endl;
    }

    void WriteError(std::ostream& out, Error::ERROR error)
    {
        char buf[512];
        if (error.inext.line >= 0)
            sprintf_s(buf, sizeof(buf), "Ошибка %d: %s, строка %d,позиция %d",
                error.id, error.message, error.inext.line, error.inext.col);
        else
            sprintf_s(buf, sizeof(buf), "Ошибка %d: %s", error.id, error.message);

        out << buf << '\n';
    }

    void Close(LOG log)
    {
        if (log.stream != NULL)
        {
            log.stream->close();
            delete log.stream;
        }
    }

    void WriteLexTable(std::ostream& out, const LT::LexTable& lextable)
    {
        out << "---- Таблица лексем ------" << std::endl;
        int cur = -1;
        for (int i = 0; i < lextable.size; i++)
        {
            int sn = lextable.table[i].sn;
            if (sn != cur)                      
            {
                if (cur != -1) out << std::endl;
                cur = sn;
                out << std::setw(2) << std::setfill('0') << sn << std::setfill(' ') << ' ';
            }
            out << lextable.table[i].lexema[0];
        }
        out << std::endl;
    }

    static const char* datatypeName(IT::IDDATATYPE datatype)
    {
        switch (datatype)
        {
        case IT::INT8: return "INT8";
        case IT::INT16: return "INT16";
        case IT::INT32: return "INT32";
        case IT::CHAR: return "CHAR";
        case IT::STR: return "STR";
        case IT::BOOL: return "BOOL";
        default: return "-";
        }
    }

    static void writeQuotedValue(std::ostream& stream, const char* text, size_t length, char quote)
    {
        stream << quote;
        for (size_t i = 0; i < length; ++i)
        {
            const char ch = text[i];
            switch (ch)
            {
            case '\n': stream << "\\n"; break;
            case '\r': stream << "\\r"; break;
            case '\t': stream << "\\t"; break;
            case '\0': stream << "\\0"; break;
            case '\\': stream << "\\\\"; break;
            default:
                if (ch == quote)
                    stream << '\\';
                stream << ch;
                break;
            }
        }
        stream << quote;
    }

    static void writeIdValue(std::ostream& stream, const IT::Entry& entry)
    {
        switch (entry.iddatatype)
        {
        case IT::STR:
            writeQuotedValue(stream, entry.value.vstr.str, entry.value.vstr.len, '"');
            break;
        case IT::CHAR:
        {
            const char ch = static_cast<char>(entry.value.vchar);
            writeQuotedValue(stream, &ch, 1, '\'');
            break;
        }
        case IT::BOOL:
            stream << (entry.value.vbool ? 't' : 'f');
            break;
        default:
            stream << entry.value.vint;
            break;
        }
    }

    void WriteIdTable(std::ostream& out, const IT::IdTable& idtable)
    {
        out << "---- Таблица идентификаторов ------" << std::endl;
        constexpr int numberWidth = 4;
        constexpr int typeWidth = 10;
        constexpr int kindWidth = 13;
        constexpr int firstEntryWidth = 21;

        out << std::right << std::setw(numberWidth) << "N" << " | "
            << std::left << std::setw(ID_MAXSIZE) << "id" << " | "
            << std::setw(typeWidth) << "тип данных" << " | "
            << std::setw(kindWidth) << "вид (V,F,P,L)" << " | "
            << std::right << std::setw(firstEntryWidth) << "первое вхождение в ТЛ" << " | "
            << "значение" << std::endl;
        for (int i = 0; i < idtable.size; i++)
        {
            const IT::Entry& e = idtable.table[i];
            std::string name(e.id, strnlen(e.id, ID_MAXSIZE));
            const char* kind = e.idtype == IT::V ? "V" : e.idtype == IT::F ? "F" : e.idtype == IT::P ? "P" : "L";

            out << std::right << std::setw(numberWidth) << i << " | "
                << std::left << std::setw(ID_MAXSIZE) << name << " | "
                << std::setw(typeWidth) << datatypeName(e.iddatatype) << " | "
                << std::setw(kindWidth) << kind << " | "
                << std::right << std::setw(firstEntryWidth) << e.idxfirstLE << " | ";

            if (e.idtype == IT::V || e.idtype == IT::L)
                writeIdValue(out, e);
            else
                out << '-';
            out << std::endl;
        }
    }
};