#pragma once
#include "FST.h"

#define GRAPH_INT8 5, \
    FST::NODE(1, FST::RELATION('i', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('8', 4)), \
    FST::NODE()

#define GRAPH_INT16 6, \
    FST::NODE(1, FST::RELATION('i', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('1', 4)), \
    FST::NODE(1, FST::RELATION('6', 5)), \
    FST::NODE()

#define GRAPH_INT32 6, \
    FST::NODE(1, FST::RELATION('i', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('3', 4)), \
    FST::NODE(1, FST::RELATION('2', 5)), \
    FST::NODE()

#define GRAPH_STRING 7, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('t', 2)), \
    FST::NODE(1, FST::RELATION('r', 3)), \
    FST::NODE(1, FST::RELATION('i', 4)), \
    FST::NODE(1, FST::RELATION('n', 5)), \
    FST::NODE(1, FST::RELATION('g', 6)), \
    FST::NODE()

#define GRAPH_CHAR 5, \
    FST::NODE(1, FST::RELATION('c', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(1, FST::RELATION('a', 3)), \
    FST::NODE(1, FST::RELATION('r', 4)), \
    FST::NODE()

#define GRAPH_BOOL 5, \
    FST::NODE(1, FST::RELATION('b', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('o', 3)), \
    FST::NODE(1, FST::RELATION('l', 4)), \
    FST::NODE()

#define GRAPH_FUNCTION 5, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE(1, FST::RELATION('u', 2)), \
    FST::NODE(1, FST::RELATION('n', 3)), \
    FST::NODE(1, FST::RELATION('c', 4)), \
    FST::NODE()

#define GRAPH_DECLARE 4, \
    FST::NODE(1, FST::RELATION('d', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('c', 3)), \
    FST::NODE()

#define GRAPH_RETURN 7, \
    FST::NODE(1, FST::RELATION('r', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE(1, FST::RELATION('u', 4)), \
    FST::NODE(1, FST::RELATION('r', 5)), \
    FST::NODE(1, FST::RELATION('n', 6)), \
    FST::NODE()

#define GRAPH_MAIN 5, \
    FST::NODE(1, FST::RELATION('m', 1)), \
    FST::NODE(1, FST::RELATION('a', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE()

#define GRAPH_PRINT 6, \
    FST::NODE(1, FST::RELATION('p', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE(1, FST::RELATION('i', 3)), \
    FST::NODE(1, FST::RELATION('n', 4)), \
    FST::NODE(1, FST::RELATION('t', 5)), \
    FST::NODE()

#define GRAPH_READ 5, \
    FST::NODE(1, FST::RELATION('r', 1)), \
    FST::NODE(1, FST::RELATION('e', 2)), \
    FST::NODE(1, FST::RELATION('a', 3)), \
    FST::NODE(1, FST::RELATION('d', 4)), \
    FST::NODE()

#define GRAPH_IS 3, \
    FST::NODE(1, FST::RELATION('i', 1)), \
    FST::NODE(1, FST::RELATION('s', 2)), \
    FST::NODE()

#define GRAPH_DO 3, \
    FST::NODE(1, FST::RELATION('d', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE()

#define GRAPH_DONE 5, \
    FST::NODE(1, FST::RELATION('d', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('n', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE()

#define GRAPH_OTHERWISE 10, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('t', 2)), \
    FST::NODE(1, FST::RELATION('h', 3)), \
    FST::NODE(1, FST::RELATION('e', 4)), \
    FST::NODE(1, FST::RELATION('r', 5)), \
    FST::NODE(1, FST::RELATION('w', 6)), \
    FST::NODE(1, FST::RELATION('i', 7)), \
    FST::NODE(1, FST::RELATION('s', 8)), \
    FST::NODE(1, FST::RELATION('e', 9)), \
    FST::NODE()

#define GRAPH_SHIFT 4, \
    FST::NODE(1, FST::RELATION('s', 1)), \
    FST::NODE(1, FST::RELATION('h', 2)), \
    FST::NODE(2, FST::RELATION('l', 3), FST::RELATION('r', 3)), \
    FST::NODE()

#define GRAPH_AND 4, \
    FST::NODE(1, FST::RELATION('a', 1)), \
    FST::NODE(1, FST::RELATION('n', 2)), \
    FST::NODE(1, FST::RELATION('d', 3)), \
    FST::NODE()

#define GRAPH_OR 3, \
    FST::NODE(1, FST::RELATION('o', 1)), \
    FST::NODE(1, FST::RELATION('r', 2)), \
    FST::NODE()

#define GRAPH_NOT 4, \
    FST::NODE(1, FST::RELATION('n', 1)), \
    FST::NODE(1, FST::RELATION('o', 2)), \
    FST::NODE(1, FST::RELATION('t', 3)), \
    FST::NODE()

#define GRAPH_TRUE 2, \
    FST::NODE(1, FST::RELATION('t', 1)), \
    FST::NODE()

#define GRAPH_FALSE 2, \
    FST::NODE(1, FST::RELATION('f', 1)), \
    FST::NODE()

#define GRAPH_ID 2, \
    FST::NODE(52, \
        FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1), \
        FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1), \
        FST::RELATION('I', 1), FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1), \
        FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1), \
        FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1), FST::RELATION('T', 1), \
        FST::RELATION('U', 1), FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1), \
        FST::RELATION('Y', 1), FST::RELATION('Z', 1), FST::RELATION('a', 1), FST::RELATION('b', 1), \
        FST::RELATION('c', 1), FST::RELATION('d', 1), FST::RELATION('e', 1), FST::RELATION('f', 1), \
        FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('i', 1), FST::RELATION('j', 1), \
        FST::RELATION('k', 1), FST::RELATION('l', 1), FST::RELATION('m', 1), FST::RELATION('n', 1), \
        FST::RELATION('o', 1), FST::RELATION('p', 1), FST::RELATION('q', 1), FST::RELATION('r', 1), \
        FST::RELATION('s', 1), FST::RELATION('t', 1), FST::RELATION('u', 1), FST::RELATION('v', 1), \
        FST::RELATION('w', 1), FST::RELATION('x', 1), FST::RELATION('y', 1), FST::RELATION('z', 1)), \
    FST::NODE(63, \
        FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1), \
        FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1), \
        FST::RELATION('I', 1), FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1), \
        FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1), \
        FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1), FST::RELATION('T', 1), \
        FST::RELATION('U', 1), FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1), \
        FST::RELATION('Y', 1), FST::RELATION('Z', 1), FST::RELATION('a', 1), FST::RELATION('b', 1), \
        FST::RELATION('c', 1), FST::RELATION('d', 1), FST::RELATION('e', 1), FST::RELATION('f', 1), \
        FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('i', 1), FST::RELATION('j', 1), \
        FST::RELATION('k', 1), FST::RELATION('l', 1), FST::RELATION('m', 1), FST::RELATION('n', 1), \
        FST::RELATION('o', 1), FST::RELATION('p', 1), FST::RELATION('q', 1), FST::RELATION('r', 1), \
        FST::RELATION('s', 1), FST::RELATION('t', 1), FST::RELATION('u', 1), FST::RELATION('v', 1), \
        FST::RELATION('w', 1), FST::RELATION('x', 1), FST::RELATION('y', 1), FST::RELATION('z', 1), \
        FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1), \
        FST::RELATION('4', 1), FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), \
        FST::RELATION('8', 1), FST::RELATION('9', 1), FST::RELATION('_', 1))

#define GRAPH_INT_LITERAL 3, \
    FST::NODE(11, \
        FST::RELATION('-', 1), \
        FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2), FST::RELATION('4', 2), \
        FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2), FST::RELATION('9', 2)), \
    FST::NODE(10, \
        FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2), FST::RELATION('4', 2), \
        FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2), FST::RELATION('9', 2)), \
    FST::NODE(10, \
        FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2), FST::RELATION('4', 2), \
        FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2), FST::RELATION('9', 2))

#define GRAPH_STRING_LITERAL 4, \
    FST::NODE(1, FST::RELATION('"', 1)), \
    FST::NODE({ \
        FST::RELATION(' ', 1), FST::RELATION('!', 1), FST::RELATION('#', 1), FST::RELATION('$', 1), \
        FST::RELATION('%', 1), FST::RELATION('&', 1), FST::RELATION('\'', 1), FST::RELATION('(', 1), \
        FST::RELATION(')', 1), FST::RELATION('*', 1), FST::RELATION('+', 1), FST::RELATION(',', 1), \
        FST::RELATION('-', 1), FST::RELATION('.', 1), FST::RELATION('/', 1), FST::RELATION('0', 1), \
        FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1), FST::RELATION('4', 1), \
        FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1), \
        FST::RELATION('9', 1), FST::RELATION(':', 1), FST::RELATION(';', 1), FST::RELATION('<', 1), \
        FST::RELATION('=', 1), FST::RELATION('>', 1), FST::RELATION('?', 1), FST::RELATION('@', 1), \
        FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1), \
        FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1), \
        FST::RELATION('I', 1), FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1), \
        FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1), \
        FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1), FST::RELATION('T', 1), \
        FST::RELATION('U', 1), FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1), \
        FST::RELATION('Y', 1), FST::RELATION('Z', 1), FST::RELATION('[', 1), FST::RELATION(']', 1), \
        FST::RELATION('^', 1), FST::RELATION('_', 1), FST::RELATION('`', 1), FST::RELATION('a', 1), \
        FST::RELATION('b', 1), FST::RELATION('c', 1), FST::RELATION('d', 1), FST::RELATION('e', 1), \
        FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('i', 1), \
        FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1), FST::RELATION('m', 1), \
        FST::RELATION('n', 1), FST::RELATION('o', 1), FST::RELATION('p', 1), FST::RELATION('q', 1), \
        FST::RELATION('r', 1), FST::RELATION('s', 1), FST::RELATION('t', 1), FST::RELATION('u', 1), \
        FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1), FST::RELATION('y', 1), \
        FST::RELATION('z', 1), FST::RELATION('{', 1), FST::RELATION('|', 1), FST::RELATION('}', 1), \
        FST::RELATION('~', 1), FST::RELATION('А', 1), FST::RELATION('Б', 1), FST::RELATION('В', 1), \
        FST::RELATION('Г', 1), FST::RELATION('Д', 1), FST::RELATION('Е', 1), FST::RELATION('Ж', 1), \
        FST::RELATION('З', 1), FST::RELATION('И', 1), FST::RELATION('Й', 1), FST::RELATION('К', 1), \
        FST::RELATION('Л', 1), FST::RELATION('М', 1), FST::RELATION('Н', 1), FST::RELATION('О', 1), \
        FST::RELATION('П', 1), FST::RELATION('Р', 1), FST::RELATION('С', 1), FST::RELATION('Т', 1), \
        FST::RELATION('У', 1), FST::RELATION('Ф', 1), FST::RELATION('Х', 1), FST::RELATION('Ц', 1), \
        FST::RELATION('Ч', 1), FST::RELATION('Ш', 1), FST::RELATION('Щ', 1), FST::RELATION('Ъ', 1), \
        FST::RELATION('Ы', 1), FST::RELATION('Ь', 1), FST::RELATION('Э', 1), FST::RELATION('Ю', 1), \
        FST::RELATION('Я', 1), FST::RELATION('а', 1), FST::RELATION('б', 1), FST::RELATION('в', 1), \
        FST::RELATION('г', 1), FST::RELATION('д', 1), FST::RELATION('е', 1), FST::RELATION('ж', 1), \
        FST::RELATION('з', 1), FST::RELATION('и', 1), FST::RELATION('й', 1), FST::RELATION('к', 1), \
        FST::RELATION('л', 1), FST::RELATION('м', 1), FST::RELATION('н', 1), FST::RELATION('о', 1), \
        FST::RELATION('п', 1), FST::RELATION('р', 1), FST::RELATION('с', 1), FST::RELATION('т', 1), \
        FST::RELATION('у', 1), FST::RELATION('ф', 1), FST::RELATION('х', 1), FST::RELATION('ц', 1), \
        FST::RELATION('ч', 1), FST::RELATION('ш', 1), FST::RELATION('щ', 1), FST::RELATION('ъ', 1), \
        FST::RELATION('ы', 1), FST::RELATION('ь', 1), FST::RELATION('э', 1), FST::RELATION('ю', 1), \
        FST::RELATION('я', 1), FST::RELATION('Ё', 1), FST::RELATION('ё', 1), FST::RELATION('\\', 2), \
        FST::RELATION('"', 3) \
    }), \
    FST::NODE(7, \
        FST::RELATION('n', 1), FST::RELATION('r', 1), FST::RELATION('t', 1), FST::RELATION('0', 1), \
        FST::RELATION('\\', 1), FST::RELATION('\'', 1), FST::RELATION('"', 1)), \
    FST::NODE()

#define GRAPH_CHAR_LITERAL 5, \
    FST::NODE(1, FST::RELATION('\'', 1)), \
    FST::NODE({ \
        FST::RELATION(' ', 3), FST::RELATION('!', 3), FST::RELATION('"', 3), FST::RELATION('#', 3), \
        FST::RELATION('$', 3), FST::RELATION('%', 3), FST::RELATION('&', 3), FST::RELATION('(', 3), \
        FST::RELATION(')', 3), FST::RELATION('*', 3), FST::RELATION('+', 3), FST::RELATION(',', 3), \
        FST::RELATION('-', 3), FST::RELATION('.', 3), FST::RELATION('/', 3), FST::RELATION('0', 3), \
        FST::RELATION('1', 3), FST::RELATION('2', 3), FST::RELATION('3', 3), FST::RELATION('4', 3), \
        FST::RELATION('5', 3), FST::RELATION('6', 3), FST::RELATION('7', 3), FST::RELATION('8', 3), \
        FST::RELATION('9', 3), FST::RELATION(':', 3), FST::RELATION(';', 3), FST::RELATION('<', 3), \
        FST::RELATION('=', 3), FST::RELATION('>', 3), FST::RELATION('?', 3), FST::RELATION('@', 3), \
        FST::RELATION('A', 3), FST::RELATION('B', 3), FST::RELATION('C', 3), FST::RELATION('D', 3), \
        FST::RELATION('E', 3), FST::RELATION('F', 3), FST::RELATION('G', 3), FST::RELATION('H', 3), \
        FST::RELATION('I', 3), FST::RELATION('J', 3), FST::RELATION('K', 3), FST::RELATION('L', 3), \
        FST::RELATION('M', 3), FST::RELATION('N', 3), FST::RELATION('O', 3), FST::RELATION('P', 3), \
        FST::RELATION('Q', 3), FST::RELATION('R', 3), FST::RELATION('S', 3), FST::RELATION('T', 3), \
        FST::RELATION('U', 3), FST::RELATION('V', 3), FST::RELATION('W', 3), FST::RELATION('X', 3), \
        FST::RELATION('Y', 3), FST::RELATION('Z', 3), FST::RELATION('[', 3), FST::RELATION(']', 3), \
        FST::RELATION('^', 3), FST::RELATION('_', 3), FST::RELATION('`', 3), FST::RELATION('a', 3), \
        FST::RELATION('b', 3), FST::RELATION('c', 3), FST::RELATION('d', 3), FST::RELATION('e', 3), \
        FST::RELATION('f', 3), FST::RELATION('g', 3), FST::RELATION('h', 3), FST::RELATION('i', 3), \
        FST::RELATION('j', 3), FST::RELATION('k', 3), FST::RELATION('l', 3), FST::RELATION('m', 3), \
        FST::RELATION('n', 3), FST::RELATION('o', 3), FST::RELATION('p', 3), FST::RELATION('q', 3), \
        FST::RELATION('r', 3), FST::RELATION('s', 3), FST::RELATION('t', 3), FST::RELATION('u', 3), \
        FST::RELATION('v', 3), FST::RELATION('w', 3), FST::RELATION('x', 3), FST::RELATION('y', 3), \
        FST::RELATION('z', 3), FST::RELATION('{', 3), FST::RELATION('|', 3), FST::RELATION('}', 3), \
        FST::RELATION('~', 3), FST::RELATION('А', 3), FST::RELATION('Б', 3), FST::RELATION('В', 3), \
        FST::RELATION('Г', 3), FST::RELATION('Д', 3), FST::RELATION('Е', 3), FST::RELATION('Ж', 3), \
        FST::RELATION('З', 3), FST::RELATION('И', 3), FST::RELATION('Й', 3), FST::RELATION('К', 3), \
        FST::RELATION('Л', 3), FST::RELATION('М', 3), FST::RELATION('Н', 3), FST::RELATION('О', 3), \
        FST::RELATION('П', 3), FST::RELATION('Р', 3), FST::RELATION('С', 3), FST::RELATION('Т', 3), \
        FST::RELATION('У', 3), FST::RELATION('Ф', 3), FST::RELATION('Х', 3), FST::RELATION('Ц', 3), \
        FST::RELATION('Ч', 3), FST::RELATION('Ш', 3), FST::RELATION('Щ', 3), FST::RELATION('Ъ', 3), \
        FST::RELATION('Ы', 3), FST::RELATION('Ь', 3), FST::RELATION('Э', 3), FST::RELATION('Ю', 3), \
        FST::RELATION('Я', 3), FST::RELATION('а', 3), FST::RELATION('б', 3), FST::RELATION('в', 3), \
        FST::RELATION('г', 3), FST::RELATION('д', 3), FST::RELATION('е', 3), FST::RELATION('ж', 3), \
        FST::RELATION('з', 3), FST::RELATION('и', 3), FST::RELATION('й', 3), FST::RELATION('к', 3), \
        FST::RELATION('л', 3), FST::RELATION('м', 3), FST::RELATION('н', 3), FST::RELATION('о', 3), \
        FST::RELATION('п', 3), FST::RELATION('р', 3), FST::RELATION('с', 3), FST::RELATION('т', 3), \
        FST::RELATION('у', 3), FST::RELATION('ф', 3), FST::RELATION('х', 3), FST::RELATION('ц', 3), \
        FST::RELATION('ч', 3), FST::RELATION('ш', 3), FST::RELATION('щ', 3), FST::RELATION('ъ', 3), \
        FST::RELATION('ы', 3), FST::RELATION('ь', 3), FST::RELATION('э', 3), FST::RELATION('ю', 3), \
        FST::RELATION('я', 3), FST::RELATION('Ё', 3), FST::RELATION('ё', 3), FST::RELATION('\\', 2) \
    }), \
    FST::NODE(7, \
        FST::RELATION('n', 3), FST::RELATION('r', 3), FST::RELATION('t', 3), FST::RELATION('0', 3), \
        FST::RELATION('\\', 3), FST::RELATION('\'', 3), FST::RELATION('"', 3)), \
    FST::NODE(1, FST::RELATION('\'', 4)), \
    FST::NODE()

namespace Lexer
{
    FST::FST typeInt8((char*)"", GRAPH_INT8);
    FST::FST typeInt16((char*)"", GRAPH_INT16);
    FST::FST typeInt32((char*)"", GRAPH_INT32);
    FST::FST typeString((char*)"", GRAPH_STRING);
    FST::FST typeChar((char*)"", GRAPH_CHAR);
    FST::FST typeBool((char*)"", GRAPH_BOOL);
    FST::FST typeFunction((char*)"", GRAPH_FUNCTION);
    FST::FST typeDeclare((char*)"", GRAPH_DECLARE);
    FST::FST typeReturn((char*)"", GRAPH_RETURN);
    FST::FST typeMain((char*)"", GRAPH_MAIN);
    FST::FST typePrint((char*)"", GRAPH_PRINT);
    FST::FST typeRead((char*)"", GRAPH_READ);
    FST::FST typeIs((char*)"", GRAPH_IS);
    FST::FST typeDo((char*)"", GRAPH_DO);
    FST::FST typeDone((char*)"", GRAPH_DONE);
    FST::FST typeOtherwise((char*)"", GRAPH_OTHERWISE);
    FST::FST typeShift((char*)"", GRAPH_SHIFT);
    FST::FST typeAnd((char*)"", GRAPH_AND);
    FST::FST typeOr((char*)"", GRAPH_OR);
    FST::FST typeNot((char*)"", GRAPH_NOT);
    FST::FST boolTrue((char*)"", GRAPH_TRUE);
    FST::FST boolFalse((char*)"", GRAPH_FALSE);
    FST::FST typeIdentificator((char*)"", GRAPH_ID);
    FST::FST typeNumbLiteral((char*)"", GRAPH_INT_LITERAL);
    FST::FST typeStrLiteral((char*)"", GRAPH_STRING_LITERAL);
    FST::FST typeCharLiteral((char*)"", GRAPH_CHAR_LITERAL);
}