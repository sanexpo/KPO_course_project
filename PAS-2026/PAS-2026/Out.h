#pragma once
#include "In.h"
#include "Parm.h"
#include "Error.h"

namespace Out
{
    void writeout(wchar_t outfile[], const In::IN& in);
    void writeouterror(wchar_t outfile[], Error::ERROR error);
};