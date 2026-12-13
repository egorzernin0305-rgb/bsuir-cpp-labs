#pragma once
#include <fstream>
#include <string>
#include <type_traits>
#include <utility>

#include "File.h"
#include "Stack.h"
#include "Exception.h"

// Для любого T: если у него есть writeBinary/readBinary — используем их,
// иначе пишем значение как есть (подходит для int, double, bool и т.п.).
namespace file_binary_detail
{
    template <typename U, typename = void>
    struct HasBinary : std::false_type {};

    template <typename U>
    struct HasBinary<U, std::void_t<
        decltype(std::declval<const U&>().writeBinary(std::declval<std::ostream&>())),
        decltype(std::declval<U&>().readBinary(std::declval<std::istream&>()))
    >> : std::true_type {};

    template <typename U>
    void writeElement(std::ostream& out, const U& value)
    {
        if constexpr (HasBinary<U>::value)
            value.writeBinary(out);
        else
            out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }

    template <typename U>
    void readElement(std::istream& in, U& value)
    {
        if constexpr (HasBinary<U>::value)
            value.readBinary(in);
        else
            in.read(reinterpret_cast<char*>(&value), sizeof(value));
    }
}

// Бинарный файл для шаблонного контейнера.
template <typename T>
class FileBin : public File
{
public:
    explicit FileBin(const std::string& path) : File(path) {}

    void save(const Stack<T>& stack) const
    {
        std::ofstream out(path_.c_str(), std::ios::binary);
        if (!out)
            throw ExceptionFile(ERR_FILE_OPEN_WRITE, "cannot open binary file for writing", path_.c_str(), "write");

        const int count = static_cast<int>(stack.size());
        out.write(reinterpret_cast<const char*>(&count), sizeof(count));
        if (!out)
            throw ExceptionFile(ERR_FILE_WRITE, "cannot write element count", path_.c_str(), "write");

        for (unsigned pos = stack.size(); pos > 0; --pos)
            file_binary_detail::writeElement(out, stack.at(pos));

        if (!out)
            throw ExceptionFile(ERR_FILE_WRITE, "error while writing binary file", path_.c_str(), "write");
    }

    void load(Stack<T>& stack) const
    {
        std::ifstream in(path_.c_str(), std::ios::binary);
        if (!in)
            throw ExceptionFile(ERR_FILE_OPEN_READ, "cannot open binary file for reading", path_.c_str(), "read");

        Stack<T> temp;
        try
        {
            int count = 0;
            in.read(reinterpret_cast<char*>(&count), sizeof(count));
            if (!in || count < 0 || count > 100000)
                throw ExceptionFile(ERR_FILE_FORMAT, "invalid element count in binary file", path_.c_str(), "read");

            for (int i = 0; i < count; ++i)
            {
                T& obj = temp.emplace();
                file_binary_detail::readElement(in, obj);
                if (!in)
                    throw ExceptionFile(ERR_FILE_READ, "error while reading binary file", path_.c_str(), "read");
            }
        }
        catch (const ExceptionVvod& e)
        {
            throw ExceptionFile(ERR_FILE_FORMAT, e.what(), path_.c_str(), "read");
        }
        catch (const ExceptionContainer& e)
        {
            throw ExceptionFile(ERR_FILE_FORMAT, e.what(), path_.c_str(), "read");
        }
        catch (const ExceptionFile& e)
        {
            throw ExceptionFile(e.getCode(), e.what(), path_.c_str(), "read");
        }

        stack.swap(temp);
    }
};
