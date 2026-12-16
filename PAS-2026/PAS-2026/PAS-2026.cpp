#include "stdafx.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <locale>
#include <cwchar>

#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lex.h"
#include "MFST.h"
#include "Sem.h"
#include "PolishNotation.h"
#include "CodeGenerator.h"

extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int wCodePageID);

int _tmain(int argc, _TCHAR* argv[])
{
    SetConsoleOutputCP(1251);
    setlocale(LC_CTYPE, "Russian");
    Log::LOG log = Log::INITLOG;
    Parm::PARM parm;
    bool parmOk = false;
    bool failed = false;
    const char* errorTitle = "Ошибки запуска транслятора";
    const char* failureStatus = "Не удалось начать трансляцию.";
    std::ostringstream details;
    std::ostringstream diagnostics;
    LEX::LEX lex;
    In::IN in{};

    try
    {
        parm = Parm::getparm(argc, argv);
        parmOk = true;

        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        errorTitle = "Ошибки лексического анализа";
        failureStatus = "Лексический анализ завершился с ошибкой.";

        in = In::getin(parm.in);
        Log::WriteIn(log, in);

        lex.lextable = LT::Create(LT_MAXSIZE);
        lex.idtable = IT::Create(TI_MAXSIZE);
        Lexer::Run(lex.lextable, lex.idtable, in, parm);
        std::cout << "Лексический анализ выполнен без ошибок.\n";
        details << "\n---- Лексический анализ ----\n";
        Log::WriteLexTable(details, lex.lextable);
        Log::WriteIdTable(details, lex.idtable);

        Out::writeout(parm.out, in);

        errorTitle = "Ошибки синтаксического анализа";
        failureStatus = "Синтаксический анализ завершился с ошибкой.";

        LT::Entry end;
        end.lexema[0] = '$';
        end.sn = lex.lextable.size > 0 ? lex.lextable.table[lex.lextable.size - 1].sn + 1 : 1;
        end.idxTI = (int)LT_TI_NULLIDX;
        LT::Add(lex.lextable, end);

        std::ofstream treeFile("tree.txt");
        if (!treeFile)
            details << "\nНе получилось открыть tree.txt.\n";
        MFST_TRACE_START(treeFile)
        MFST::Mfst mfst(lex, GRB::getGreibach(), treeFile);

        if (mfst.start(details, diagnostics))
        {
            std::cout << "Синтаксический анализ выполнен без ошибок.\n";
            mfst.savededucation();
            mfst.printrules(details);

            errorTitle = "Ошибки семантического анализа";
            failureStatus = "Семантический анализ завершился с ошибкой.";
            if (Sem::Analyze(lex, diagnostics))
            {
                std::cout << "Семантический анализ выполнен без ошибок.\n";

                errorTitle = "Ошибки построения ОПЗ";
                failureStatus = "Не удалось построить обратную польскую запись.";
                details << "\n---- Обратная польская запись ----\n" << "Преобразованные выражения\n";
                const auto expressions = FindExpressions(lex.lextable);
                for (const auto& expression : expressions)
                {
                    if (!PolishNotation(expression.first, expression.end,
                                        lex.lextable, lex.idtable, details))
                    {
                        const auto& token = lex.lextable.table[expression.first];
                        throw ERROR_THROW_IN(700, token.sn, token.column);
                    }
                }
                details << "\n---- Таблица лексем после построения ОПЗ ----";
                PrintLexTable(lex.lextable, details);
                std::cout << "Обратная польская запись построена.\n";

                errorTitle = "Ошибки генерации кода";
                failureStatus = "Не удалось сгенерировать ассемблерный код.";
                Gen::Generate(lex.lextable, lex.idtable, expressions, parm.asmPath);
                std::cout << "Ассемблерный код сгенерирован. Создан файл out.asm.\n";
            }
            else
                failed = true;
        }
        else
        {
            failed = true;
            if (diagnostics.str().empty())
                diagnostics << "Синтаксический разбор не завершился.\n";
        }
    }
    catch (Error::ERROR e)
    {
        failed = true;
        Log::WriteError(diagnostics, e);

        if (parmOk)
            Out::writeouterror(parm.out, e);
    }

    if (failed)
    {
        std::cout << failureStatus << '\n';
        if (log.stream)
        {
            *log.stream << "\n---- " << errorTitle << " ----\n"
                        << diagnostics.str();

            char logPath[1024]{};
            if (std::wcstombs(logPath, parm.log, sizeof(logPath)) !=
                static_cast<std::size_t>(-1))
            {
                std::cout << "Подробности в журнале " << logPath << ".\n";
            }
        }
        else
            std::cout << diagnostics.str();
    }

    if (log.stream)
        *log.stream << details.str();

    LT::Delete(lex.lextable);
    IT::Delete(lex.idtable);
    Log::Close(log);
    delete[] in.text;
    return 0;
};