#include "stdafx.h"
#include "IT.h"
#include "Error.h"
#include <cstring>

namespace IT
{
    IdTable Create(int size)
    {
        if (size <= 0 || size > TI_MAXSIZE)
            throw ERROR_THROW(116);
        IdTable it;
        it.maxsize = size;
        it.size = 0;
        it.table = new Entry[size];
        return it;
    }

    void Add(IdTable& idtable, Entry entry)
    {
        if (idtable.size >= idtable.maxsize)
            throw ERROR_THROW(128);
        idtable.table[idtable.size++] = entry;
    }

    Entry GetEntry(IdTable& idtable, int n)
    {
        if (n < 0 || n >= idtable.size)
            throw ERROR_THROW(1);
        return idtable.table[n];
    }

    int IsId(IdTable& idtable, char id[ID_MAXSIZE])
    {
        for (int i = 0; i < idtable.size; i++)
            if (strncmp(idtable.table[i].id, id, ID_MAXSIZE) == 0)
                return i;
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable)
    {
        delete[] idtable.table;
        idtable.table = NULL;
        idtable.size = 0;
        idtable.maxsize = 0;
    }
};