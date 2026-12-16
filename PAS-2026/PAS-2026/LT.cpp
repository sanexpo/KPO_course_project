#include "stdafx.h"
#include "LT.h"
#include "Error.h"

namespace LT
{
    LexTable Create(int size)
    {
        if (size <= 0 || size > LT_MAXSIZE)
            throw ERROR_THROW(116);
        LexTable lt;
        lt.maxsize = size;
        lt.size = 0;
        lt.table = new Entry[size];
        return lt;
    }

    void Add(LexTable& lextable, Entry entry)
    {
        if (lextable.size >= lextable.maxsize)
            throw ERROR_THROW(127);
        lextable.table[lextable.size++] = entry;
    }

    Entry GetEntry(LexTable& lextable, int n)
    {
        if (n < 0 || n >= lextable.size)
            throw ERROR_THROW(1);
        return lextable.table[n];
    }

    void Delete(LexTable& lextable)
    {
        delete[] lextable.table;
        lextable.table = NULL;
        lextable.size = 0;
        lextable.maxsize = 0;
    }
};