#pragma once
#include "LT.h"
#include "IT.h"
#include "In.h"
#include "Parm.h"

namespace Lexer
{
    void Run(LT::LexTable& lextable, IT::IdTable& idtable, const In::IN& in, Parm::PARM parm);
}

namespace LEX
{
    struct LEX
    {
        LT::LexTable lextable = { 0, 0, NULL };
        IT::IdTable idtable = { 0, 0, NULL };
    };
}
