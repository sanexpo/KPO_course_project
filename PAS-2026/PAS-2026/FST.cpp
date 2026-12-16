#include "stdafx.h"
#include "FST.h"
#include <algorithm>
#include <cstring>  
#include <cstdarg>  
#include <utility>   

namespace FST
{
    RELATION::RELATION(char c, short ns) : symbol(c), nnode(ns)
    {
    }

    NODE::NODE()
    {
        n_relation = 0;
        relations = NULL;
    }
    NODE::NODE(std::initializer_list<RELATION> transitions)
        : n_relation(static_cast<short>(transitions.size())),
          relations(new RELATION[transitions.size()])
    {
        std::copy(transitions.begin(), transitions.end(), relations);
    }
    NODE::NODE(short n, RELATION rel, ...)
    {
        n_relation = n;
        relations = new RELATION[n];
        relations[0] = rel;
        va_list args;
        va_start(args, rel);
        for (short i = 1; i < n; i++)
            relations[i] = va_arg(args, RELATION);
        va_end(args);
    }
    FST::FST(char* s, short ns, NODE n, ...)
    {
        string = s;
        nstates = ns;
        nodes = new NODE[ns];
        nodes[0] = n;
        va_list args;
        va_start(args, n);
        for (int k = 1; k < ns; k++)
            nodes[k] = va_arg(args, NODE);
        va_end(args);
        rstates = new int[nstates];
        memset(rstates, 0xff, sizeof(int) * nstates);
        rstates[0] = 0;
        position = -1;
    }
    bool step(FST& fst, int*& rstates)
    {
        bool rc = false;
        const char symbol = fst.string[fst.position];
        std::swap(rstates, fst.rstates);

        for (short i = 0; i < fst.nstates; i++)
        {
            if (rstates[i] == fst.position)
            {
                for (short j = 0; j < fst.nodes[i].n_relation; j++)
                {
                    const RELATION& relation = fst.nodes[i].relations[j];
                    if (relation.symbol == symbol)
                    {
                        fst.rstates[relation.nnode] = fst.position + 1;
                        rc = true;
                    }
                }
            }
        }

        return rc;
    }
    bool execute(FST& fst)
    {
        int* rstates = new int[fst.nstates];
        memset(rstates, 0xff, sizeof(int) * fst.nstates);
        int lstring = static_cast<int>(strlen(fst.string));
        bool rc = true;
        for (int i = 0; i < lstring && rc; i++)
        {
            fst.position++;
            rc = step(fst, rstates);
        }
        delete[] rstates;
        return (rc ? (fst.rstates[fst.nstates - 1] == lstring) : rc);
    }
}
