#pragma once
#include <cstddef>
#include <initializer_list>

namespace FST
{
    struct RELATION      // ребро:символ - > вершина графа перехода конечного автомата
    {
        char symbol;
        short nnode;  // номер смежной вершины
        RELATION(char c = 0x00, short ns = 0);
    };
    struct NODE  // вершина графа перехода
    {
        short n_relation;  // количество инциндентных ребер
        RELATION* relations;  // инциндентные ребра
        NODE();
        NODE(std::initializer_list<RELATION> transitions);
        NODE(
            short n,    // количество инциндентных ребёр
            RELATION rel, ...  //список ребер
        );
    };
    struct FST  //недетерминированный конечный автомат
    {
        char* string;    // цепочка (строка, завершается 0x00)
        int position;    // текущая позиция в строке
        short nstates;    // количество состояний автомата
        NODE* nodes;    // граф переходов: [0] - начальное состояние, [nstate - 1] - конечное
        int* rstates;    // возможные состояния автомата на данной позиции
        FST(
            char* s,    // цепочка (строка, завершается 0x00)
            short ns,    // количество состояний автомата
            NODE n, ...    // список состояний (граф переходов)
        );
    };
    bool execute(      // выполнить распознавание цепочки
        FST& fst      // недетермированный конечный автомат
    );
}
