#include "Input.h"
#include "Exception.h"
#include "String.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace
{
    void printInputError(const ExceptionVvod& e)
    {
        std::cout << "error [" << e.getCode() << "]: " << e.what();
        if (e.getField()[0] != '\0')
            std::cout << " (" << e.getField() << ")";
        std::cout << ", try again" << std::endl;
    }

    bool isLatinLetter(unsigned char c)
    {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }

    // Кириллица в UTF-8: U+0400..U+04FF кодируется двумя байтами 0xD0/0xD1 + 0x80..0xBF.
    bool isCyrillicUtf8(const std::string& text, std::size_t& pos)
    {
        if (pos + 1 >= text.size())
            return false;

        const unsigned char first = static_cast<unsigned char>(text[pos]);
        const unsigned char second = static_cast<unsigned char>(text[pos + 1]);

        if ((first == 0xD0 || first == 0xD1) && second >= 0x80 && second <= 0xBF)
        {
            pos += 2;
            return true;
        }
        return false;
    }

    // Кириллица в CP1251: А-я, а также Ё и ё.
    bool isCyrillicCp1251(unsigned char c)
    {
        return c >= 0xC0 || c == 0xA8 || c == 0xB8;
    }

    int daysInMonth(int month, int year)
    {
        static const int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (month == 2)
        {
            const bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            return leap ? 29 : 28;
        }
        return days[month - 1];
    }
}

namespace Input
{
    void validateInt(int value, int min, int max, const char* field)
    {
        if (value < min || value > max)
            throw ExceptionVvod(ERR_INPUT_NUMBER_RANGE, "value is out of range", field);
    }

    void validateDouble(double value, double min, double max, const char* field)
    {
        if (!std::isfinite(value))
            throw ExceptionVvod(ERR_INPUT_NOT_NUMBER, "value is not a finite number", field);
        if (value < min || value > max)
            throw ExceptionVvod(ERR_INPUT_NUMBER_RANGE, "value is out of range", field);
    }

    void validateName(const std::string& value, const char* field)
    {
        if (value.empty())
            throw ExceptionVvod(ERR_INPUT_NAME_EMPTY, "name is empty", field);

        if (value.size() > static_cast<std::size_t>(MAX_LENGTH))
            throw ExceptionVvod(ERR_INPUT_NAME_LONG, "name is too long", field);

        enum class Alphabet { None, Latin, Cyrillic };
        Alphabet alphabet = Alphabet::None;

        for (std::size_t i = 0; i < value.size(); )
        {
            const unsigned char c = static_cast<unsigned char>(value[i]);

            if (isLatinLetter(c))
            {
                if (alphabet == Alphabet::Cyrillic)
                    throw ExceptionVvod(ERR_INPUT_NAME_MIXED, "name mixes Latin and Cyrillic letters", field);
                alphabet = Alphabet::Latin;
                ++i;
            }
            else if (c >= 0x80)
            {
                if (alphabet == Alphabet::Latin)
                    throw ExceptionVvod(ERR_INPUT_NAME_MIXED, "name mixes Latin and Cyrillic letters", field);

                if (isCyrillicUtf8(value, i))
                {
                    alphabet = Alphabet::Cyrillic;
                }
                else if (isCyrillicCp1251(c))
                {
                    alphabet = Alphabet::Cyrillic;
                    ++i;
                }
                else
                {
                    throw ExceptionVvod(ERR_INPUT_NAME_SYMBOL, "name contains an invalid character", field);
                }
            }
            else
            {
                throw ExceptionVvod(ERR_INPUT_NAME_SYMBOL, "name contains a digit or symbol", field);
            }
        }
    }

    void validateDate(const std::string& value, const char* field)
    {
        // Формат строго DD.MM.YYYY.
        if (value.size() != 10 || value[2] != '.' || value[5] != '.')
            throw ExceptionVvod(ERR_INPUT_DATE_FORMAT, "date must be in format DD.MM.YYYY", field);

        for (int i = 0; i < 10; ++i)
        {
            if (i == 2 || i == 5)
                continue;
            if (!std::isdigit(static_cast<unsigned char>(value[i])))
                throw ExceptionVvod(ERR_INPUT_DATE_FORMAT, "date must be in format DD.MM.YYYY", field);
        }

        const int month = parseInt(value.substr(3, 2), 0, 99, field);
        if (month < 1 || month > 12)
            throw ExceptionVvod(ERR_INPUT_DATE_MONTH, "month must be in range 01..12", field);

        const int year = parseInt(value.substr(6, 4), 0, 9999, field);
        if (year < MIN_YEAR || year > MAX_YEAR)
            throw ExceptionVvod(ERR_INPUT_DATE_YEAR, "year is out of range", field);

        const int day = parseInt(value.substr(0, 2), 0, 99, field);
        if (day < 1 || day > daysInMonth(month, year))
            throw ExceptionVvod(ERR_INPUT_DATE_DAY, "day is out of range for this month", field);
    }

    int parseInt(const std::string& text, int min, int max, const char* field)
    {
        if (text.empty())
            throw ExceptionVvod(ERR_INPUT_EMPTY, "empty input", field);

        std::size_t used = 0;
        int value = 0;
        try
        {
            value = std::stoi(text, &used);
        }
        catch (const std::out_of_range&)
        {
            throw ExceptionVvod(ERR_INPUT_NUMBER_RANGE, "number is out of range", field);
        }
        catch (const std::exception&)
        {
            throw ExceptionVvod(ERR_INPUT_NOT_NUMBER, "not an integer", field);
        }

        if (used != text.size())
            throw ExceptionVvod(ERR_INPUT_NOT_NUMBER, "not an integer", field);

        validateInt(value, min, max, field);
        return value;
    }

    double parseDouble(const std::string& text, double min, double max, const char* field)
    {
        if (text.empty())
            throw ExceptionVvod(ERR_INPUT_EMPTY, "empty input", field);

        std::size_t used = 0;
        double value = 0.0;
        try
        {
            value = std::stod(text, &used);
        }
        catch (const std::out_of_range&)
        {
            throw ExceptionVvod(ERR_INPUT_NUMBER_RANGE, "number is out of range", field);
        }
        catch (const std::exception&)
        {
            throw ExceptionVvod(ERR_INPUT_NOT_NUMBER, "not a number", field);
        }

        if (used != text.size())
            throw ExceptionVvod(ERR_INPUT_NOT_NUMBER, "not a number", field);

        validateDouble(value, min, max, field);
        return value;
    }

    int readInt(const char* prompt, int min, int max, const char* field)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                throw ExceptionFile(ERR_FILE_EOF, "end of input", "console", "read");

            try
            {
                return parseInt(line, min, max, field);
            }
            catch (const ExceptionVvod& e)
            {
                printInputError(e);
            }
        }
    }

    double readDouble(const char* prompt, double min, double max, const char* field)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                throw ExceptionFile(ERR_FILE_EOF, "end of input", "console", "read");

            try
            {
                return parseDouble(line, min, max, field);
            }
            catch (const ExceptionVvod& e)
            {
                printInputError(e);
            }
        }
    }

    std::string readName(const char* prompt, const char* field)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                throw ExceptionFile(ERR_FILE_EOF, "end of input", "console", "read");

            try
            {
                validateName(line, field);
                return line;
            }
            catch (const ExceptionVvod& e)
            {
                printInputError(e);
            }
        }
    }

    std::string readDate(const char* prompt, const char* field)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                throw ExceptionFile(ERR_FILE_EOF, "end of input", "console", "read");

            try
            {
                validateDate(line, field);
                return line;
            }
            catch (const ExceptionVvod& e)
            {
                printInputError(e);
            }
        }
    }

    bool readBool(const char* prompt, const char* field)
    {
        const int value = readInt(prompt, 0, 1, field);
        return value == 1;
    }

    std::string readLine(const char* prompt, const char* field)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                throw ExceptionFile(ERR_FILE_EOF, "end of input", "console", "read");

            if (!line.empty())
                return line;

            std::cout << "error [" << ERR_INPUT_LINE_EMPTY << "]: empty input (" << field
                      << "), try again" << std::endl;
        }
    }

    std::string readFileLine(std::istream& in, const char* field)
    {
        std::string line;
        if (!std::getline(in, line))
        {
            const std::string message = std::string("unexpected end of file while reading ") + field;
            throw ExceptionFile(ERR_FILE_READ, message.c_str(), "", "read");
        }
        return line;
    }
}
