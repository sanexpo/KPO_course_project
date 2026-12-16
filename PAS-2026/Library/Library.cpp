#include <Windows.h>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>

constexpr int MaxString = 255;
enum { Int8 = 1, Int16 = 2, Char = 4, String = 5, Bool = 6 };

extern "C"
{
    void __stdcall pas_init()
    {
        SetConsoleCP(1251);
        SetConsoleOutputCP(1251);
    }

    void __stdcall pas_fail(int error)
    {
        const char* messages[] = {
            "division by zero", "integer overflow",
            "invalid shift count", "invalid console input"
        };
        std::cerr << "PAS-2026: " << messages[error - 1] << '\n';
        std::exit(1);
    }

    char* __stdcall pas_copy(char* buffer, const char* text)
    {
        int i = 0;
        for (; i < MaxString && text[i]; ++i)
            buffer[i] = text[i];
        buffer[i] = '\0';
        return buffer;
    }

    char* __stdcall pas_concat(char* buffer, const char* first, const char* second)
    {
        pas_copy(buffer, first);
        int i = static_cast<int>(std::strlen(buffer));
        while (i < MaxString && *second)
            buffer[i++] = *second++;
        buffer[i] = '\0';
        return buffer;
    }

    int __stdcall pas_str_compare(const char* first, const char* second)
    {
        while (*first && *first == *second)
        {
            ++first;
            ++second;
        }
        return static_cast<unsigned char>(*first) - static_cast<unsigned char>(*second);
    }

    void __stdcall pas_print(int type, std::uintptr_t value)
    {
        switch (type)
        {
        case String: std::cout << reinterpret_cast<const char*>(value); break;
        case Char:   std::cout << static_cast<char>(value); break;
        case Bool:   std::cout << (value ? 't' : 'f'); break;
        default:     std::cout << static_cast<int>(value); break;
        }
    }

    void __stdcall pas_read(int type, void* address)
    {
        char text[MaxString + 1];
        if (!std::cin.getline(text, sizeof(text)))
            pas_fail(4);

        auto* buffer = static_cast<char*>(address);
        if (type == String)
        {
            pas_copy(buffer, text);
            return;
        }
        if (type == Char || type == Bool)
        {
            const auto length = std::cin.gcount() - (std::cin.eof() ? 0 : 1);
            if (length != 1 || (type == Bool && text[0] != 't' && text[0] != 'f'))
                pas_fail(4);
            *buffer = type == Char ? text[0] : (text[0] == 't');
            return;
        }

        char* end;
        const auto value = std::strtoll(text, &end, 10);
        if (end == text || *end || std::isspace(static_cast<unsigned char>(text[0]))
            || value < INT32_MIN || value > INT32_MAX)
            pas_fail(4);

        int bytes = 4;
        if (type == Int8)
        {
            if (value < -128 || value > 127)
                pas_fail(4);
            bytes = 1;
        }
        else if (type == Int16)
        {
            if (value < -32768 || value > 32767)
                pas_fail(4);
            bytes = 2;
        }
        const auto number = static_cast<std::int32_t>(value);
        std::memcpy(address, &number, bytes);
    }
}
