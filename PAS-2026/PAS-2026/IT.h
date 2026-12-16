#pragma once
#define ID_MAXSIZE      15           // максимальное количество символов в идентификаторе
#define TI_MAXSIZE      4096        // максимальное количество строк в таблице идентификаторов
#define TI_INT_DEFAULT  0x00000000  // значение по умолчанию для типа integer
#define TI_STR_DEFAULT  0x00        // значение по умолчанию для типа string
#define TI_NULLIDX      (-1)  // нет элемента таблицы идентификаторов
#define TI_STR_MAXSIZE  255

namespace IT                        // таблица идентификаторов
{
    enum IDDATATYPE { NONE, INT8, INT16, INT32, CHAR, STR, BOOL };
    enum IDTYPE { V = 1, F = 2, P = 3, L = 4 }; // типы идентификаторов: переменная, функция, параметр, литерал

    struct Entry                    // строка таблицы идентификаторов
    {
        int         idxfirstLE;             // индекс первой строки в таблице лексем
        char        id[ID_MAXSIZE];         // идентификатор (автоматически усекается до ID_MAXSIZE)
        IDDATATYPE  iddatatype;             // тип данных
        IDTYPE      idtype;                 // тип идентификатора
        int         scopeId;                // индекс функции-владельца или TI_NULLIDX
        union
        {
            int vint;                       // целочисленное значение
            unsigned char vchar;
            bool vbool;
            struct
            {
                unsigned int len;                   // количество символов в string
                char str[TI_STR_MAXSIZE + 1];   // символы string
            } vstr;                         // значение string
        } value;                            // значение идентификатора
    };

    struct IdTable                  // экземпляр таблицы идентификаторов
    {
        int maxsize;                // емкость таблицы идентификаторов < TI_MAXSIZE
        int size;                   // текущий размер таблицы идентификаторов < maxsize
        Entry* table;               // массив строк таблицы идентификаторов
    };
    IdTable Create(                 // создать таблицу идентификаторов
        int size                    // емкость таблицы идентификаторов < TI_MAXSIZE
    );
    void Add(                       // добавить строку в таблицу идентификаторов
        IdTable& idtable,           // экземпляр таблицы идентификаторов
        Entry entry                 // строка таблицы идентификаторов
    );
    Entry GetEntry(                 // получить строку таблицы идентификаторов
        IdTable& idtable,           // экземпляр таблицы идентификаторов
        int n                       // номер получаемой строки
    );
    int IsId(                       // возврат: номер строки (если есть), TI_NULLIDX (если нет)
        IdTable& idtable,           // экземпляр таблицы идентификаторов
        char id[ID_MAXSIZE]         // идентификатор
    );
    void Delete(IdTable& idtable);  // удалить таблицу идентификаторов (освободить память)
};
