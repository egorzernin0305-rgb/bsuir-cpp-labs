#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Stack.h"
#include "VM.h"
#include "String.h"
#include "Monoblock.h"
#include "Laptop.h"
#include "Tablet.h"

// ---------- ввод ----------

namespace menu_utils
{
    // Читает целое число из строки. Возвращает false, если ввод закончился.
    inline bool readInt(const char* prompt, int& value)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
                return false;
            try
            {
                std::size_t used = 0;
                value = std::stoi(line, &used);
                if (used == line.size())
                    return true;
            }
            catch (const std::exception&) {}
            std::cout << "wrong input, try again" << std::endl;
        }
    }

    // Ввод одного объекта через operator>>. При ошибке спрашиваем заново.
    // Возвращает false, если ввод закончился.
    template <typename T>
    inline bool inputObject(T& obj)
    {
        while (true)
        {
            try
            {
                std::cin >> obj;
                if (std::cin)
                    return true;
                if (std::cin.eof())
                    return false;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "wrong input, try again" << std::endl;
            }
            catch (const std::invalid_argument& e)
            {
                std::cout << "error: " << e.what() << ", try again" << std::endl;
            }
        }
    }

    inline bool sameString(const String& a, const String& b)
    {
        return !(a < b) && !(b < a);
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

    // Показывает стек и спрашивает позицию
    bool askPosition(const char* prompt, int& pos)
    {
        if (stack_.empty())
        {
            std::cout << "stack is empty" << std::endl;
            return false;
        }
        printStack();
        if (!menu_utils::readInt(prompt, pos))
            return false;
        if (pos < 1 || pos > static_cast<int>(stack_.size()))
        {
            std::cout << "no such position" << std::endl;
            return false;
        }
        return true;
    }

    void addElement()
    {
        T& obj = stack_.emplace();                  // новый объект на вершине
        if (!menu_utils::inputObject(obj))
            stack_.remove(1);                       // ввод оборвался - убираем недозаполненный объект
        else
            std::cout << "added to the top of the stack" << std::endl;
    }

    void removeElement()
    {
        int pos;
        if (askPosition("position to delete (1 = top): ", pos))
        {
            stack_.remove(static_cast<unsigned>(pos));
            std::cout << "deleted" << std::endl;
        }
    }

    void editElement()
    {
        int pos;
        if (askPosition("position to edit: ", pos))
        {
            std::cout << "re-enter all fields:" << std::endl;
            menu_utils::inputObject(stack_.at(static_cast<unsigned>(pos)));
        }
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
        int mode;
        if (!menu_utils::readInt("choice: ", mode))
            return;

        if (mode == 1)
        {
            std::cout << "brand: ";
            String brand;
            std::cin >> brand;
            if (!std::cin)
                return;
            showFound([&brand](const T& obj) { return menu_utils::sameString(obj.getBrand(), brand); });
        }
        else if (mode == 2)
        {
            int year;
            if (!menu_utils::readInt("year: ", year))
                return;
            showFound([year](const T& obj) { return obj.getYear() == year; });
        }
        else
            std::cout << "no such mode" << std::endl;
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
                      << "1 - add element (push)\n"
                      << "2 - delete element (any position)\n"
                      << "3 - print stack\n"
                      << "4 - search element\n"
                      << "5 - edit element\n"
                      << "0 - back\n";
            int choice;
            if (!menu_utils::readInt("choice: ", choice) || choice == 0)
                return;

            switch (choice)
            {
            case 1: addElement(); break;
            case 2: removeElement(); break;
            case 3: std::cout << std::endl; printStack(); break;
            case 4: searchElement(); break;
            case 5: editElement(); break;
            default: std::cout << "no such item" << std::endl;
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
        while (true)
        {
            std::cout << "\n=========== MAIN MENU ===========\n"
                      << "1 - stack of Monoblock (" << monoblocks_.size() << ")\n"
                      << "2 - stack of Laptop    (" << laptops_.size() << ")\n"
                      << "3 - stack of Tablet    (" << tablets_.size() << ")\n"
                      << "0 - exit\n";
            int choice;
            if (!menu_utils::readInt("choice: ", choice) || choice == 0)
                break;

            switch (choice)
            {
            case 1: monoblocks_.run(); break;
            case 2: laptops_.run(); break;
            case 3: tablets_.run(); break;
            default: std::cout << "no such item" << std::endl;
            }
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
