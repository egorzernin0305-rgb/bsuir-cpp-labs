#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Stack.h"
#include "Exception.h"
#include "Input.h"
#include "VM.h"
#include "String.h"
#include "Monoblock.h"
#include "Laptop.h"
#include "Tablet.h"

namespace menu_utils
{
    inline bool sameString(const String& a, const String& b)
    {
        return !(a < b) && !(b < a);
    }

    inline void printVvodError(const ExceptionVvod& e)
    {
        std::cout << "input error [" << e.getCode() << "]: " << e.what();
        if (e.getField()[0] != '\0')
            std::cout << " (" << e.getField() << ")";
        std::cout << std::endl;
    }

    inline void printContainerError(const ExceptionContainer& e)
    {
        std::cout << "container error [" << e.getCode() << "]: " << e.what()
                  << " (position: " << e.getPosition() << ", size: " << e.getSize() << ")" << std::endl;
    }

    inline void printFileError(const ExceptionFile& e)
    {
        std::cout << "file error [" << e.getCode() << "]: " << e.what();
        if (e.getFileName()[0] != '\0')
            std::cout << " (file: " << e.getFileName() << ")";
        if (e.getOperation()[0] != '\0')
            std::cout << " [operation: " << e.getOperation() << "]";
        std::cout << std::endl;
    }
}

// ---------- меню одного стека объектов типа T ----------

template <typename T>
class StackMenu
{
private:
    Stack<T> stack_;                                // стек объектов
    const char* name_;                              // название типа для меню

    // Вывод: сначала сам шаблон (Stack::print), потом таблицей
    void printStack()
    {
        if (stack_.empty())
        {
            std::cout << "stack is empty" << std::endl;
            return;
        }
        stack_.print();

        std::vector<VM*> items;
        stack_.forEach([&items](T& obj) { items.push_back(&obj); });
        std::cout << std::endl;
        VM::printTable(items.data(), static_cast<int>(items.size()));
    }

    // Показывает стек и спрашивает позицию (Input сам повторяет ввод при ошибке)
    int askPosition(const char* prompt)
    {
        if (stack_.empty())
            throw ExceptionContainer(ERR_CONTAINER_EMPTY, "stack is empty", 1, 0);

        printStack();
        return Input::readInt(prompt, 1, 10000, "position");
    }

    void addElement()
    {
        T& obj = stack_.emplace();                  // новый объект на вершине
        try
        {
            obj.read();                             // ввод через библиотеку Input
        }
        catch (...)
        {
            stack_.remove(1);                       // не оставляем недозаполненный объект
            throw;
        }
        std::cout << "added to the top of the stack" << std::endl;
    }

    void removeElement()
    {
        const int pos = askPosition("position to delete (1 = top): ");
        stack_.remove(static_cast<unsigned>(pos));
        std::cout << "deleted" << std::endl;
    }

    void editElement()
    {
        const int pos = askPosition("position to edit: ");
        std::cout << "re-enter all fields:" << std::endl;
        stack_.at(static_cast<unsigned>(pos)).read();
    }

    // Находит все элементы, подходящие под pred, и показывает их позиции и таблицу
    template <typename Pred>
    void showFound(Pred pred)
    {
        std::vector<VM*> found;
        std::vector<unsigned> positions;

        unsigned pos = stack_.find(pred);
        while (pos != 0)
        {
            positions.push_back(pos);
            found.push_back(&stack_.at(pos));
            pos = stack_.find(pred, pos + 1);       // ищем дальше
        }

        if (found.empty())
        {
            std::cout << "nothing found" << std::endl;
            return;
        }
        std::cout << "found " << found.size() << ", positions in stack:";
        for (unsigned p : positions)
            std::cout << ' ' << p;
        std::cout << std::endl;
        VM::printTable(found.data(), static_cast<int>(found.size()));
    }

    void searchElement()
    {
        if (stack_.empty())
        {
            std::cout << "stack is empty" << std::endl;
            return;
        }

        std::cout << "\nsearch by: 1 - brand, 2 - year" << std::endl;
        const int mode = Input::readInt("choice: ", 1, 2, "search mode");

        if (mode == 1)
        {
            const std::string brand = Input::readName("brand: ", "brand");
            const String search(brand.c_str());
            showFound([&search](const T& obj) { return menu_utils::sameString(obj.getBrand(), search); });
        }
        else
        {
            const int year = Input::readInt("year: ", Input::MIN_YEAR, Input::MAX_YEAR, "year");
            showFound([year](const T& obj) { return obj.getYear() == year; });
        }
    }

    // Сохранение стека в файл (снизу вверх, чтобы при загрузке сохранить порядок)
    void saveToFile()
    {
        const std::string fileName = Input::readLine("file name: ", "file name");
        std::ofstream out(fileName.c_str());
        if (!out)
            throw ExceptionFile(ERR_FILE_OPEN_WRITE, "cannot open file for writing", fileName.c_str(), "write");

        out << stack_.size() << '\n';
        for (unsigned pos = stack_.size(); pos > 0; --pos)
            stack_.at(pos).save(out);

        if (!out)
            throw ExceptionFile(ERR_FILE_WRITE, "error while writing file", fileName.c_str(), "write");

        std::cout << "saved " << stack_.size() << " element(s) to " << fileName << std::endl;
    }

    // Загрузка стека из файла. Сначала читаем во временный стек: при ошибке текущий не портится.
    void loadFromFile()
    {
        const std::string fileName = Input::readLine("file name: ", "file name");
        std::ifstream in(fileName.c_str());
        if (!in)
            throw ExceptionFile(ERR_FILE_OPEN_READ, "cannot open file for reading", fileName.c_str(), "read");

        Stack<T> temp;
        try
        {
            const unsigned count = static_cast<unsigned>(
                Input::parseInt(Input::readFileLine(in, "element count"), 0, 10000, "element count"));

            for (unsigned i = 0; i < count; ++i)
            {
                T& obj = temp.emplace();
                obj.load(in);
            }
        }
        catch (const ExceptionVvod& e)
        {
            // Неверные данные внутри файла — это ошибка формата файла.
            const std::string message = std::string("invalid data in file: ") + e.what();
            throw ExceptionFile(ERR_FILE_FORMAT, message.c_str(), fileName.c_str(), "read");
        }
        catch (const ExceptionFile& e)
        {
            throw ExceptionFile(e.getCode(), e.what(), fileName.c_str(), e.getOperation());
        }

        stack_.swap(temp);
        std::cout << "loaded " << stack_.size() << " element(s) from " << fileName << std::endl;
    }

public:
    explicit StackMenu(const char* name) : name_(name) {}

    unsigned size() const { return stack_.size(); }
    void clear() { stack_.clear(); }

    // Меню одного стека (цикл до выбора выхода)
    void run()
    {
        while (true)
        {
            std::cout << "\n===== Stack<" << name_ << "> (elements: " << stack_.size() << ") =====\n"
                      << "1 - add element\n"
                      << "2 - delete element (any position)\n"
                      << "3 - print stack\n"
                      << "4 - search element\n"
                      << "5 - edit element\n"
                      << "6 - save to file\n"
                      << "7 - load from file\n"
                      << "0 - back\n";

            const int choice = Input::readInt("choice: ", 0, 7, "menu item");
            if (choice == 0)
                return;

            try
            {
                switch (choice)
                {
                case 1: addElement(); break;
                case 2: removeElement(); break;
                case 3: std::cout << std::endl; printStack(); break;
                case 4: searchElement(); break;
                case 5: editElement(); break;
                case 6:
                    try { saveToFile(); }
                    catch (const ExceptionFile& e) { menu_utils::printFileError(e); }
                    break;
                case 7:
                    try { loadFromFile(); }
                    catch (const ExceptionFile& e) { menu_utils::printFileError(e); }
                    break;
                }
            }
            catch (const ExceptionVvod& e)
            {
                menu_utils::printVvodError(e);
            }
            catch (const ExceptionContainer& e)
            {
                menu_utils::printContainerError(e);
            }
        }
    }
};

// ---------- главное меню ----------

class MainMenu
{
private:
    StackMenu<Monoblock> monoblocks_{"Monoblock"};
    StackMenu<Laptop> laptops_{"Laptop"};
    StackMenu<Tablet> tablets_{"Tablet"};

public:
    // Зацикливание программы: меню повторяется, пока не выбран выход
    void run()
    {
        try
        {
            while (true)
            {
                std::cout << "\n=========== MAIN MENU ===========\n"
                          << "1 - stack of Monoblock (" << monoblocks_.size() << ")\n"
                          << "2 - stack of Laptop    (" << laptops_.size() << ")\n"
                          << "3 - stack of Tablet    (" << tablets_.size() << ")\n"
                          << "0 - exit\n";

                const int choice = Input::readInt("choice: ", 0, 3, "menu item");
                if (choice == 0)
                    break;

                switch (choice)
                {
                case 1: monoblocks_.run(); break;
                case 2: laptops_.run(); break;
                case 3: tablets_.run(); break;
                }
            }
        }
        catch (const ExceptionFile& e)
        {
            menu_utils::printFileError(e);
        }
        catch (const ExceptionVvod& e)
        {
            menu_utils::printVvodError(e);
        }
        catch (const ExceptionContainer& e)
        {
            menu_utils::printContainerError(e);
        }

        // Очищаем стеки (деструкторы объектов вызываются здесь) и смотрим счётчики
        std::cout << std::endl << "--- deleting all objects ---" << std::endl;
        tablets_.clear();
        laptops_.clear();
        monoblocks_.clear();

        std::cout << "created:   " << VM::getCreated() << std::endl;
        std::cout << "destroyed: " << VM::getDestroyed() << std::endl;
        std::cout << "alive:     " << VM::getAlive() << std::endl;
    }
};
