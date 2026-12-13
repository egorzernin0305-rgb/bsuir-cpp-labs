#include "TableUtils.h"

#include <iomanip>
#include <sstream>
#include <string>

namespace
{
    const int CELL_WIDTH = 12;                      // ширина ячейки таблицы

    // Ширина строки в символах, а не в байтах:
    // продолжения UTF-8 (10xxxxxx) не считаются отдельными символами.
    int textWidth(const std::string& text)
    {
        int width = 0;
        for (unsigned char c : text)
        {
            if ((c & 0xC0) != 0x80)
                ++width;
        }
        return width;
    }

    void printCell(const std::string& text)
    {
        std::cout << "| " << text;
        int pad = CELL_WIDTH - textWidth(text);
        while (pad-- > 0)
            std::cout << ' ';
        std::cout << ' ';
    }
}

void cell(const char* text)
{
    printCell(text == nullptr ? std::string() : std::string(text));
}

void cell(const String& s)
{
    printCell(s.c_str());
}

void cell(int value)
{
    std::cout << "| " << std::left << std::setw(CELL_WIDTH) << value << ' ';
}

void cell(double value)
{
    std::ostringstream text;
    text << std::fixed << std::setprecision(1) << value;
    cell(text.str().c_str());
}

void dashes(int count)
{
    for (int i = 0; i < count; i++)
        cell("-");
}

void print_separator()
{
    std::cout << "    ";
    for (int i = 0; i < COLUMNS; i++)
        std::cout << '+' << std::string(CELL_WIDTH + 2, '-');
    std::cout << '+' << std::endl;
}
