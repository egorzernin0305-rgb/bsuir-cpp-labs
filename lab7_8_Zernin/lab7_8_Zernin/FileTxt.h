#pragma once
#include <fstream>
#include <string>

#include "File.h"
#include "Stack.h"
#include "Exception.h"
#include "Input.h"

// Текстовый файл для шаблонного контейнера.
// Умеет работать с любым T, для которого перегружены operator<< / operator>>
// (для объектов иерархии VM они пишут поля через виртуальные save/load).
template <typename T>
class FileTxt : public File
{
public:
    explicit FileTxt(const std::string& path) : File(path) {}

    // Сохранение: количество элементов, затем сами элементы (снизу вверх).
    void save(const Stack<T>& stack) const
    {
        std::ofstream out(path_.c_str());
        if (!out)
            throw ExceptionFile(ERR_FILE_OPEN_WRITE, "cannot open text file for writing", path_.c_str(), "write");

        out << stack.size() << '\n';
        for (unsigned pos = stack.size(); pos > 0; --pos)
            out << stack.at(pos);

        if (!out)
            throw ExceptionFile(ERR_FILE_WRITE, "error while writing text file", path_.c_str(), "write");
    }

    // Загрузка во временный стек: при ошибке текущий стек не меняется.
    void load(Stack<T>& stack) const
    {
        std::ifstream in(path_.c_str());
        if (!in)
            throw ExceptionFile(ERR_FILE_OPEN_READ, "cannot open text file for reading", path_.c_str(), "read");

        Stack<T> temp;
        try
        {
            const int count = Input::parseInt(
                Input::readFileLine(in, "element count"), 0, 100000, "element count");

            for (int i = 0; i < count; ++i)
            {
                T& obj = temp.emplace();
                in >> obj;                          // operator>> для std::ifstream
                if (!in)
                    throw ExceptionFile(ERR_FILE_READ, "error while reading text file", path_.c_str(), "read");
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
