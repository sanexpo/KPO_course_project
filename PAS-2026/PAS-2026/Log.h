#pragma once
#include <fstream>
#include "In.h"
#include "Parm.h"
#include "Error.h"
#include "LT.h"        
#include "IT.h" 

namespace Log
{
    struct LOG
    {
        wchar_t logfile[PARM_MAX_SIZE];
        std::ofstream* stream;
    };

    static const LOG INITLOG = { L"", NULL };
    LOG getlog(wchar_t logfile[]);
    void WriteLine(LOG log, char* c, ...);
    void WriteLine(LOG log, wchar_t* c, ...);
    void WriteLog(LOG log);
    void WriteParm(LOG log, Parm::PARM parm);
    void WriteIn(LOG log, const In::IN& in);
    void WriteError(std::ostream& out, Error::ERROR error);
    void WriteLexTable(std::ostream& out, const LT::LexTable& lextable);
    void WriteIdTable(std::ostream& out, const IT::IdTable& idtable);
    void Close(LOG log);
};