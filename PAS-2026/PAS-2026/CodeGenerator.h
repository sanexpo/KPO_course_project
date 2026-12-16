#pragma once

#include "PolishNotation.h"

namespace Gen
{
    void Generate(const LT::LexTable& lex, const IT::IdTable& ids, const std::vector<Expression>& expressions, const wchar_t* path);
}
