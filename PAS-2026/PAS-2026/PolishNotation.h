#pragma once
#include <iosfwd>
#include <vector>
#include "LT.h"
#include "IT.h"

struct Expression
{
    int first;
    int end;
};

bool PolishNotation(int first, int end, LT::LexTable& lextable, const IT::IdTable& idtable, std::ostream& out);
std::vector<Expression> FindExpressions(const LT::LexTable& lextable);
void PrintLexTable(const LT::LexTable& lextable, std::ostream& out);
