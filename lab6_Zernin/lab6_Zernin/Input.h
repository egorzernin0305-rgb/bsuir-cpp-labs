#pragma once
#include <iosfwd>
#include <string>

// Своя библиотека ввода и проверки данных.
// Все read-методы сами обрабатывают ошибки ввода и повторяют ввод,
// а наружу выбрасывают только ExceptionFile при конце потока.
namespace Input
{
    const int MIN_YEAR = 1940;
    const int MAX_YEAR = 2100;

    int readInt(const char* prompt, int min, int max, const char* field);
    double readDouble(const char* prompt, double min, double max, const char* field);
    std::string readName(const char* prompt, const char* field);
    std::string readDate(const char* prompt, const char* field);
    bool readBool(const char* prompt, const char* field);
    std::string readLine(const char* prompt, const char* field);

    // Разбор строк без чтения с консоли (используется в read-методах и при загрузке из файла).
    int parseInt(const std::string& text, int min, int max, const char* field);
    double parseDouble(const std::string& text, double min, double max, const char* field);

    // Проверки для сеттеров классов.
    void validateInt(int value, int min, int max, const char* field);
    void validateDouble(double value, double min, double max, const char* field);
    void validateName(const std::string& value, const char* field);
    void validateDate(const std::string& value, const char* field);

    // Строка из файла; при конце файла выбрасывает ExceptionFile.
    std::string readFileLine(std::istream& in, const char* field);
}
