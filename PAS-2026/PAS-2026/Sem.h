#pragma once
#include <iosfwd>
#include "Lex.h"

namespace Sem
{
    bool Analyze(LEX::LEX& lex, std::ostream& diagnostics);
}
