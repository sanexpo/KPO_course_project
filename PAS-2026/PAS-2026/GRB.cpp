#include "stdafx.h"
#include "GRB.h"
#include "LT.h"
#include <algorithm>
#include <cstring>
#define GRB_ERROR_SERIES 600
namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)
    Greibach greibach(NS('S'), TS('$'), {
        //функции до main и сама main
        Rule(NS('S'), GRB_ERROR_SERIES + 0, {
            Rule::Chain({TS('f'), TS('t'), NS('H'), NS('S')}),
            Rule::Chain({TS('f'), TS('t'), TS('m'), TS('('), TS(')'), TS('{'), NS('N'), NS('P')}),
            Rule::Chain({TS('f'), TS('t'), TS('m'), TS('('), TS(')'), TS('{'), NS('N')})
        }),
        //обычные функции после main
        Rule(NS('P'), GRB_ERROR_SERIES + 0, {
            Rule::Chain({TS('f'), TS('t'), NS('H'), NS('P')}),
            Rule::Chain({TS('f'), TS('t'), NS('H')})
        }),
        //заголовок и тело обычной функции после func и типа
        Rule(NS('H'), GRB_ERROR_SERIES + 0, {
            Rule::Chain({TS('i'), TS('('), TS(')'), TS('{'), NS('N')}),
            Rule::Chain({TS('i'), TS('('), NS('F'), TS('{'), NS('N')})
        }),
        //параметры функции
        Rule(NS('F'), GRB_ERROR_SERIES + 3, {
            Rule::Chain({TS('d'), TS('t'), TS('i'), TS(')')}),
            Rule::Chain({TS('d'), TS('t'), TS('i'), TS(','), NS('F')})
        }),
        //тело функции
        Rule(NS('N'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS('r'), NS('E'), TS(';'), TS('}')}),
            Rule::Chain({TS('r'), NS('E'), TS(';'), NS('N')}),
            Rule::Chain({TS('d'), NS('D'), NS('N')}),
            Rule::Chain({TS('i'), NS('I'), NS('N')}),
            Rule::Chain({TS('p'), TS('['), NS('L'), TS(';'), NS('N')}),
            Rule::Chain({TS('b'), TS('['), TS('i'), TS(']'), TS(';'), NS('N')}),
            Rule::Chain({TS('q'), TS('('), NS('E'), TS(')'), TS('{'), NS('B'), NS('J')})
        }),
        //тело do done
        Rule(NS('B'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS('}')}),
            Rule::Chain({TS('r'), NS('E'), TS(';'), NS('B')}),
            Rule::Chain({TS('d'), NS('D'), NS('B')}),
            Rule::Chain({TS('i'), NS('I'), NS('B')}),
            Rule::Chain({TS('p'), TS('['), NS('L'), TS(';'), NS('B')}),
            Rule::Chain({TS('b'), TS('['), TS('i'), TS(']'), TS(';'), NS('B')}),
            Rule::Chain({TS('q'), TS('('), NS('E'), TS(')'), TS('{'), NS('B'), NS('K')})
        }),
        //объявление после dec
        Rule(NS('D'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS('t'), TS('i'), TS(';')}),
            Rule::Chain({TS('t'), TS('i'), TS('='), NS('E'), TS(';')})
        }),
        //инструкции после имени
        Rule(NS('I'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS('='), NS('E'), TS(';')}),
            Rule::Chain({TS('('), TS(')'), TS(';')}),
            Rule::Chain({TS('('), NS('W'), TS(';')})
        }),
        //элементы print
        Rule(NS('L'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS('i'), TS(']')}),
            Rule::Chain({TS('l'), TS(']')}),
            Rule::Chain({TS('i'), TS(','), NS('L')}),
            Rule::Chain({TS('l'), TS(','), NS('L')})
        }),
        //выражение
        Rule(NS('E'), GRB_ERROR_SERIES + 2, {
            Rule::Chain({TS('i'), TS('('), TS(')'), NS('M')}),
            Rule::Chain({TS('i'), TS('('), TS(')')}),
            Rule::Chain({TS('i'), TS('('), NS('W'), NS('M')}),
            Rule::Chain({TS('i'), TS('('), NS('W')}),
            Rule::Chain({TS('i'), NS('M')}),
            Rule::Chain({TS('i')}),
            Rule::Chain({TS('l'), NS('M')}),
            Rule::Chain({TS('l')}),
            Rule::Chain({TS('('), NS('E'), TS(')'), NS('M')}),
            Rule::Chain({TS('('), NS('E'), TS(')')}),
            Rule::Chain({TS('n'), NS('E')})
        }),
        //операция
        Rule(NS('M'), GRB_ERROR_SERIES + 2, {
            Rule::Chain({TS('v'), NS('E')}),
            Rule::Chain({TS('s'), NS('E')}),
            Rule::Chain({TS('c'), NS('E')}),
            Rule::Chain({TS('a'), NS('E')}),
            Rule::Chain({TS('o'), NS('E')})
        }),
        //передаваемые аргументы в функцию
        Rule(NS('W'), GRB_ERROR_SERIES + 4, {
            Rule::Chain({TS('i'), TS('('), TS(')'), NS('C')}),
            Rule::Chain({TS('i'), TS('('), NS('W'), NS('C')}),
            Rule::Chain({TS('i'), NS('C')}),
            Rule::Chain({TS('l'), NS('C')}),
            Rule::Chain({TS('('), NS('E'), TS(')'), NS('C')}),
            Rule::Chain({TS('n'), NS('W')})
        }),
        //продолжение аргумента
        Rule(NS('C'), GRB_ERROR_SERIES + 4, {
            Rule::Chain({TS(')')}),
            Rule::Chain({TS(','), NS('W')}),
            Rule::Chain({TS('v'), NS('W')}),
            Rule::Chain({TS('s'), NS('W')}),
            Rule::Chain({TS('c'), NS('W')}),
            Rule::Chain({TS('a'), NS('W')}),
            Rule::Chain({TS('o'), NS('W')})
        }),
        //otherwise do done
        Rule(NS('J'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS(LEX_OTHERWISE), TS('{'), NS('B'), NS('N')}),
            Rule::Chain({TS('r'), NS('E'), TS(';'), TS('}')}),
            Rule::Chain({TS('r'), NS('E'), TS(';'), NS('N')}),
            Rule::Chain({TS('d'), NS('D'), NS('N')}),
            Rule::Chain({TS('i'), NS('I'), NS('N')}),
            Rule::Chain({TS('p'), TS('['), NS('L'), TS(';'), NS('N')}),
            Rule::Chain({TS('b'), TS('['), TS('i'), TS(']'), TS(';'), NS('N')}),
            Rule::Chain({TS('q'), TS('('), NS('E'), TS(')'), TS('{'), NS('B'), NS('J')})
        }),
        //вложенный is
        Rule(NS('K'), GRB_ERROR_SERIES + 1, {
            Rule::Chain({TS(LEX_OTHERWISE), TS('{'), NS('B'), NS('B')}),
            Rule::Chain({TS('}')}),
            Rule::Chain({TS('r'), NS('E'), TS(';'), NS('B')}),
            Rule::Chain({TS('d'), NS('D'), NS('B')}),
            Rule::Chain({TS('i'), NS('I'), NS('B')}),
            Rule::Chain({TS('p'), TS('['), NS('L'), TS(';'), NS('B')}),
            Rule::Chain({TS('b'), TS('['), TS('i'), TS(']'), TS(';'), NS('B')}),
            Rule::Chain({TS('q'), TS('('), NS('E'), TS(')'), TS('{'), NS('B'), NS('K')})
        })
    });

    Rule::Chain::Chain(std::initializer_list<GRBALPHABET> symbols)
    {
        size = static_cast<short>(symbols.size());
        nt = new GRBALPHABET[size];
        std::copy(symbols.begin(), symbols.end(), nt);
    };
    Rule::Rule(GRBALPHABET pnn, int piderror, std::initializer_list<Chain> pchains)
    {
        nn = pnn;
        iderror = piderror;
        size = static_cast<short>(pchains.size());
        chains = new Chain[size];
        std::copy(pchains.begin(), pchains.end(), chains);
    };
    Greibach::Greibach(GRBALPHABET pstartN, GRBALPHABET pstbottom, std::initializer_list<Rule> prules)
    {
        startN = pstartN;
        stbottomT = pstbottom;
        size = static_cast<short>(prules.size());
        rules = new Rule[size];
        std::copy(prules.begin(), prules.end(), rules);
    };

    Greibach getGreibach() { return greibach; };

    short Greibach::getRule(GRBALPHABET pnn, Rule& prule)
    {
        short rc = -1;
        short k = 0;
        while (k < size && rules[k].nn != pnn) k++;
        if (k < size) prule = rules[rc = k];
        return rc;
    };

    Rule Greibach::getRule(short n)
    {
        Rule rc;
        if (n < size) rc = rules[n];
        return rc;
    };

    char* Rule::getCRule(char* b, short nchain)
    {
        char bchain[200];
        b[0] = Chain::alphabet_to_char(nn); b[1] = '-'; b[2] = '>'; b[3] = 0x00;
        chains[nchain].getCChain(bchain);
        strcat_s(b, sizeof(bchain) + 5, bchain);
        return b;
    };

    short Rule::getNextChain(GRBALPHABET t, Rule::Chain& pchain, short j)
    {
        short rc = -1;
        while (j < size && chains[j].nt[0] != t) ++j;
        rc = (j < size ? j : -1);
        if (rc >= 0) pchain = chains[rc];
        return rc;
    };

    char* Rule::Chain::getCChain(char* b)
    {
        for (int i = 0; i < size; i++) b[i] = Chain::alphabet_to_char(nt[i]);
        b[size] = 0x00;
        return b;
    };
};