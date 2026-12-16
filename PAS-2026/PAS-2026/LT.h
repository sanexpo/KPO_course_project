#pragma once
#include <string>
#include "IT.h"
#define LEXEMA_FIXSIZE 1            // фиксированный размер лексемы
#define LT_MAXSIZE     4096         // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX  TI_NULLIDX   // нет элемента таблицы идентификаторов
#define LEX_TYPE       't'          // лексема для типа данных
#define LEX_ID         'i'          // лексема для идентификатора
#define LEX_LITERAL    'l'          // лексема для литерала
#define LEX_FUNCTION   'f'          // лексема для func
#define LEX_DECLARE    'd'          // лексема для dec
#define LEX_RETURN     'r'          // лексема для return
#define LEX_PRINT      'p'          // лексема для print
#define LEX_SEMICOLON  ';'          // лексема для ;
#define LEX_COMMA      ','          // лексема для ,
#define LEX_LEFTBRACE  '{'          // внутренний код do
#define LEX_BRACELET   '}'          // внутренний код done
#define LEX_LEFTHESIS  '('          // лексема для (
#define LEX_RiGHTHESIS ')'          // лексема для )
#define LEX_PLUS       'v'          // лексема для +
#define LEX_MINUS      'v'          // лексема для -
#define LEX_STAR       'v'          // лексема для *
#define LEX_DIRSLASH   'v'          // лексема для /
#define LEX_MAIN       'm'          // лексема для main
#define LEX_ASSIGN     '='          // лексема для =
#define LEX_READ       'b'          // лексема для read
#define LEX_IF         'q'          // лексема для is
#define LEX_OTHERWISE  'w'          // лексема для otherwise
#define LEX_SHIFT      's'          // лексема для сдвигов shl и shr
#define LEX_COMPARE    'c'          // лексема для операций сравнения
#define LEX_AND        'a'          // лексема для and
#define LEX_OR         'o'          // лексема для or
#define LEX_NOT        'n'          // лексема для not
#define LEX_AT         '@'          // маркер вызова функции в ОПЗ с количеством аргументов
#define LEX_FILL       '#'          // заполнитель свободных позиций в таблице лексем после построения ОПЗ

namespace LT                        // таблица лексем
{
    enum class Operator
    {
        None, Assign, Add, Subtract, Multiply, Divide, ShiftLeft, ShiftRight,
        Less, Greater, Equal, NotEqual, LessEqual, GreaterEqual, And, Or, Not
    };

    struct Entry                    // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];    // лексема
        int  sn;                        // номер строки в исходном тексте
        int  idxTI;                     // индекс в таблице идентификаторов или LT_TI_NULLIDX
        IT::IDDATATYPE datatype = IT::NONE;
        Operator operation = Operator::None;
        int column = -1;
        std::string unresolvedName;
        int arity = 0;
    };

    struct LexTable                 // экземпляр таблицы лексем
    {
        int maxsize;                // емкость таблицы лексем < LT_MAXSIZE
        int size;                   // текущий размер таблицы лексем < maxsize
        Entry* table;               // массив строк таблицы лексем
    };
    LexTable Create(                // создать таблицу лексем
        int size                    // емкость таблицы лексем < LT_MAXSIZE
    );
    void Add(                       // добавить строку в таблицу лексем
        LexTable& lextable,         // экземпляр таблицы лексем
        Entry entry                 // строка таблицы лексем
    );
    Entry GetEntry(                 // получить строку таблицы лексем
        LexTable& lextable,         // экземпляр таблицы лексем
        int n                       // номер получаемой строки
    );
    void Delete(LexTable& lextable);    // удалить таблицу лексем (освободить память)
};
