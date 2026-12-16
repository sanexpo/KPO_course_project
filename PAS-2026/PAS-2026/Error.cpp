#include "stdafx.h"
#include "Error.h"
namespace Error
{
    // Серии кодов ошибок транслятора
    // 0 -  99 - системные ошибки
    // 100 - 109 - обработка параметров командной строки
    // 110 - 119 - работа с файлами, проверка исходного текста при чтении и создание таблиц
    // 120 - 199 - лексический анализ (определены коды в пределах 120-130)
    // 300 - 399 - семантический анализ (300-314)
    // 600 - 699 - синтаксический анализ (600-604)
    // 700 - 799 - построение обратной польской записи и генерация ассемблерного кода
    // 700 - построение ОПЗ или подготовка выражения при генерации
    // 701 - запись файла ассемблерного кода
    ERROR errors[ERROR_MAX_ENTRY] =
    {
       ERROR_ENTRY(0, "Недопустимый код ошибки"),
       ERROR_ENTRY(1, "Системный сбой"),
       ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
       ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
       ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
       ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
       ERROR_ENTRY(100, "Параметр -in должен быть задан"),
       ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102),ERROR_ENTRY_NODEF(103),
       ERROR_ENTRY(104, "Превышена длина входного параметра"),
       ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106),  ERROR_ENTRY_NODEF(107),
       ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
       ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
       ERROR_ENTRY(111, "Недопустимый символ в исходном файле (-in)"),
       ERROR_ENTRY(112, "Ошибка при создании файла протокола(-log)"),
       ERROR_ENTRY(113, "Незакрытый строковый литерал"),
       ERROR_ENTRY(114, "Превышен максимальный размер исходного файла"),
       ERROR_ENTRY(115, "Ошибка при создании выходного файла (-out)"),
       ERROR_ENTRY(116, "Недопустимая емкость таблицы"), ERROR_ENTRY_NODEF(117), ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119),
       ERROR_ENTRY(120, "Неопознанная лексема"),
       ERROR_ENTRY_NODEF(121),
       ERROR_ENTRY(122, "Повторное объявление идентификатора"),
       ERROR_ENTRY(123, "Целочисленный литерал вне диапазона int32"),
       ERROR_ENTRY(124, "Длина строкового литерала превышает допустимую (255 символов)"),
       ERROR_ENTRY_NODEF(125),
       ERROR_ENTRY(126, "Повторное определение main"),
       ERROR_ENTRY(127, "Переполнение таблицы лексем"),
       ERROR_ENTRY(128, "Переполнение таблицы идентификаторов"),
       ERROR_ENTRY(129, "Неизвестная управляющая последовательность в литерале"),
       ERROR_ENTRY(130, "Символьный литерал должен содержать один символ"),
       ERROR_ENTRY_NODEF(131), ERROR_ENTRY_NODEF(132), ERROR_ENTRY_NODEF(133), ERROR_ENTRY_NODEF(134),
       ERROR_ENTRY_NODEF(135), ERROR_ENTRY_NODEF(136), ERROR_ENTRY_NODEF(137), ERROR_ENTRY_NODEF(138), ERROR_ENTRY_NODEF(139), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
       ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
       ERROR_ENTRY_NODEF100(200),
       ERROR_ENTRY(300, "Переменная или параметр не объявлены в доступной области"),
       ERROR_ENTRY(301, "Повторное объявление в одной области видимости"),
       ERROR_ENTRY(302, "Повторное объявление функции"),
       ERROR_ENTRY(303, "Недопустимые или несовместимые типы операндов"),
       ERROR_ENTRY(304, "Неверное количество аргументов"),
       ERROR_ENTRY(305, "Неверный тип аргумента"),
       ERROR_ENTRY(306, "Несовместимый тип при присваивании или инициализации"),
       ERROR_ENTRY(307, "Неверный тип возвращаемого значения"),
       ERROR_ENTRY(308, "Деление на ноль"),
       ERROR_ENTRY(309, "Значение вне диапазона целочисленного типа"),
       ERROR_ENTRY(310, "Условие is должно иметь тип bool"),
       ERROR_ENTRY(311, "Функция main должна иметь тип int16"),
       ERROR_ENTRY(312, "Имя совпадает с именем стандартной функции"),
       ERROR_ENTRY(313, "Вызываемая функция не объявлена"),
       ERROR_ENTRY(314, "Вызываемый идентификатор не является функцией"),
       ERROR_ENTRY_NODEF(315), ERROR_ENTRY_NODEF(316), ERROR_ENTRY_NODEF(317),
       ERROR_ENTRY_NODEF(318), ERROR_ENTRY_NODEF(319),
       ERROR_ENTRY_NODEF10(320), ERROR_ENTRY_NODEF10(330), ERROR_ENTRY_NODEF10(340),
       ERROR_ENTRY_NODEF10(350), ERROR_ENTRY_NODEF10(360), ERROR_ENTRY_NODEF10(370),
       ERROR_ENTRY_NODEF10(380), ERROR_ENTRY_NODEF10(390),
       ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
       ERROR_ENTRY(600, "Неверная структура программы"),
       ERROR_ENTRY(601, "Ошибочный оператор"),
       ERROR_ENTRY(602, "Ошибка в выражении"),
       ERROR_ENTRY(603, "Ошибка в параметрах функции"),
       ERROR_ENTRY(604, "Ошибка в параметрах вызываемой функции"),
       ERROR_ENTRY_NODEF(605), ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607), ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
       ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640), ERROR_ENTRY_NODEF10(650),
       ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680), ERROR_ENTRY_NODEF10(690), ERROR_ENTRY(700, "Не удалось подготовить выражение для генерации"),
       ERROR_ENTRY(701, "Не удалось записать файл ассемблерного кода"),
       ERROR_ENTRY_NODEF(702), ERROR_ENTRY_NODEF(703), ERROR_ENTRY_NODEF(704),
       ERROR_ENTRY_NODEF(705), ERROR_ENTRY_NODEF(706), ERROR_ENTRY_NODEF(707),
       ERROR_ENTRY_NODEF(708), ERROR_ENTRY_NODEF(709),
       ERROR_ENTRY_NODEF10(710), ERROR_ENTRY_NODEF10(720), ERROR_ENTRY_NODEF10(730),
       ERROR_ENTRY_NODEF10(740), ERROR_ENTRY_NODEF10(750), ERROR_ENTRY_NODEF10(760),
       ERROR_ENTRY_NODEF10(770), ERROR_ENTRY_NODEF10(780), ERROR_ENTRY_NODEF10(790), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

    ERROR geterror(int id)
    {
        if (id < 0 || id >= ERROR_MAX_ENTRY)
            id = 0;
        ERROR e = errors[id];
        e.inext.line = -1;
        e.inext.col = -1;
        return e;
    }

    ERROR geterrorin(int id, int line = -1, int col = -1)
    {
        ERROR e = geterror(id);
        e.inext.line = line;
        e.inext.col = col;
        return e;
    }
};