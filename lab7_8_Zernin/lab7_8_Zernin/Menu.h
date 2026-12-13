#pragma once
#include <fstream>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <vector>

#include "Stack.h"
#include "Iterator.h"
#include "Algorithm.h"
#include "Exception.h"
#include "Input.h"
#include "VM.h"
#include "String.h"
#include "Monoblock.h"
#include "Laptop.h"
#include "Tablet.h"
#include "FileTxt.h"
#include "FileBin.h"

namespace menu_utils
{
    // Фиксированные имена файлов (отдельный файл на каждый стек).
    const char* const MONOBLOCK_TXT = "monoblock.txt";
    const char* const LAPTOP_TXT = "laptop.txt";
    const char* const TABLET_TXT = "tablet.txt";

    const char* const MONOBLOCK_BIN = "monoblock.bin";
    const char* const LAPTOP_BIN = "laptop.bin";
    const char* const TABLET_BIN = "tablet.bin";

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
        Algorithm::for_each(stack_.begin(), stack_.end(),
                            [&items](T& obj) { items.push_back(&obj); });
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

    // Находит все элементы, подходящие под pred, и показывает их позиции и таблицу.
    // Используются только итераторы и общие алгоритмы из Algorithm.h —
    // тот же код работает и для стека, и для std::list.
    template <typename Pred>
    void showFound(Pred pred)
    {
        const std::size_t count = Algorithm::count_if(stack_.begin(), stack_.end(), pred);
        if (count == 0)
        {
            std::cout << "nothing found" << std::endl;
            return;
        }

        std::vector<VM*> found;
        Algorithm::filter(stack_.begin(), stack_.end(), pred, std::back_inserter(found));

        std::cout << "found " << count << ", positions in stack:";
        unsigned pos = 1;
        for (auto it = stack_.begin(); it != stack_.end(); ++it, ++pos)
            if (pred(*it))
                std::cout << ' ' << pos;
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

    // Минимум и максимум по году через Algorithm::min_element / max_element
    void showMinMax()
    {
        if (stack_.empty())
        {
            std::cout << "stack is empty" << std::endl;
            return;
        }

        const auto byYear = [](const T& a, const T& b) { return a.getYear() < b.getYear(); };
        const auto minIt = Algorithm::min_element(stack_.begin(), stack_.end(), byYear);
        const auto maxIt = Algorithm::max_element(stack_.begin(), stack_.end(), byYear);

        std::cout << "min by year: " << *minIt << std::endl;
        std::cout << "max by year: " << *maxIt << std::endl;
    }

public:
    explicit StackMenu(const char* name) : name_(name) {}

    unsigned size() const { return stack_.size(); }
    void clear() { stack_.clear(); }

    // Обмен содержимым (нужен для атомарной загрузки всех стеков)
    void swapWith(Stack<T>& other) noexcept { stack_.swap(other); }

    // Сохранение/загрузка одного стека (используются глобальными операциями меню)
    void saveText(const std::string& path) const { FileTxt<T>(path).save(stack_); }
    void saveBinary(const std::string& path) const { FileBin<T>(path).save(stack_); }
    void loadText(const std::string& path) { FileTxt<T>(path).load(stack_); }
    void loadBinary(const std::string& path) { FileBin<T>(path).load(stack_); }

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
                      << "6 - min/max element (by year)\n"
                      << "0 - back\n";

            const int choice = Input::readInt("choice: ", 0, 6, "menu item");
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
                case 6: showMinMax(); break;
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

    // Загрузка всех трёх стеков: сначала во временные, потом замена.
    // Если любой файл битый, текущие данные не меняются.
    void loadAll(int source)
    {
        if (source == 2)
        {
            Stack<Monoblock> m;
            FileTxt<Monoblock>(menu_utils::MONOBLOCK_TXT).load(m);
            Stack<Laptop> l;
            FileTxt<Laptop>(menu_utils::LAPTOP_TXT).load(l);
            Stack<Tablet> t;
            FileTxt<Tablet>(menu_utils::TABLET_TXT).load(t);

            monoblocks_.swapWith(m);
            laptops_.swapWith(l);
            tablets_.swapWith(t);
        }
        else
        {
            Stack<Monoblock> m;
            FileBin<Monoblock>(menu_utils::MONOBLOCK_BIN).load(m);
            Stack<Laptop> l;
            FileBin<Laptop>(menu_utils::LAPTOP_BIN).load(l);
            Stack<Tablet> t;
            FileBin<Tablet>(menu_utils::TABLET_BIN).load(t);

            monoblocks_.swapWith(m);
            laptops_.swapWith(l);
            tablets_.swapWith(t);
        }
    }

    // Вопрос при запуске: клавиатура / текстовые файлы / бинарные файлы
    void loadSource()
    {
        while (true)
        {
            std::cout << "\nwhere to load data from?\n"
                      << "1 - keyboard\n"
                      << "2 - text files (" << menu_utils::MONOBLOCK_TXT << ", ...)\n"
                      << "3 - binary files (" << menu_utils::MONOBLOCK_BIN << ", ...)\n";

            const int source = Input::readInt("source: ", 1, 3, "source");
            if (source == 1)
                return;

            try
            {
                loadAll(source);
                std::cout << "loaded from " << (source == 2 ? "text" : "binary") << " files: "
                          << "Monoblock " << monoblocks_.size()
                          << ", Laptop " << laptops_.size()
                          << ", Tablet " << tablets_.size() << std::endl;
                return;
            }
            catch (const ExceptionFile& e)
            {
                if (e.getCode() == ERR_FILE_EOF)
                    throw;                          // конец консольного ввода
                menu_utils::printFileError(e);
                std::cout << "choose another source or start with keyboard" << std::endl;
            }
        }
    }

    bool saveAllText()
    {
        bool ok = true;
        try { monoblocks_.saveText(menu_utils::MONOBLOCK_TXT); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }
        try { laptops_.saveText(menu_utils::LAPTOP_TXT); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }
        try { tablets_.saveText(menu_utils::TABLET_TXT); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }

        std::cout << (ok ? "saved to text files" : "text files were not fully saved") << std::endl;
        return ok;
    }

    bool saveAllBinary()
    {
        bool ok = true;
        try { monoblocks_.saveBinary(menu_utils::MONOBLOCK_BIN); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }
        try { laptops_.saveBinary(menu_utils::LAPTOP_BIN); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }
        try { tablets_.saveBinary(menu_utils::TABLET_BIN); }
        catch (const ExceptionFile& e) { menu_utils::printFileError(e); ok = false; }

        std::cout << (ok ? "saved to binary files" : "binary files were not fully saved") << std::endl;
        return ok;
    }

    // Проверка после сохранения: читаем файлы заново во временные стеки.
    void verifyText()
    {
        Stack<Monoblock> m;
        FileTxt<Monoblock>(menu_utils::MONOBLOCK_TXT).load(m);
        Stack<Laptop> l;
        FileTxt<Laptop>(menu_utils::LAPTOP_TXT).load(l);
        Stack<Tablet> t;
        FileTxt<Tablet>(menu_utils::TABLET_TXT).load(t);

        std::cout << "verified text files: "
                  << "Monoblock " << m.size()
                  << ", Laptop " << l.size()
                  << ", Tablet " << t.size() << std::endl;
    }

    void verifyBinary()
    {
        Stack<Monoblock> m;
        FileBin<Monoblock>(menu_utils::MONOBLOCK_BIN).load(m);
        Stack<Laptop> l;
        FileBin<Laptop>(menu_utils::LAPTOP_BIN).load(l);
        Stack<Tablet> t;
        FileBin<Tablet>(menu_utils::TABLET_BIN).load(t);

        std::cout << "verified binary files: "
                  << "Monoblock " << m.size()
                  << ", Laptop " << l.size()
                  << ", Tablet " << t.size() << std::endl;
    }

    // Вопрос при выходе: куда сохранять
    void saveOnExit()
    {
        std::cout << "\nsave before exit?\n"
                  << "1 - text files\n"
                  << "2 - binary files\n"
                  << "3 - both\n"
                  << "0 - do not save\n";

        const int destination = Input::readInt("save: ", 0, 3, "save mode");
        if (destination == 0)
            return;

        bool saved = true;
        if (destination == 1 || destination == 3)
            saved = saveAllText() && saved;
        if (destination == 2 || destination == 3)
            saved = saveAllBinary() && saved;

        if (saved)
        {
            try
            {
                if (destination == 1 || destination == 3)
                    verifyText();
                if (destination == 2 || destination == 3)
                    verifyBinary();
            }
            catch (const ExceptionFile& e)
            {
                menu_utils::printFileError(e);
            }
        }
    }

    // Сохранение по требованию (во время работы), с такой же проверкой.
    void saveNow()
    {
        std::cout << "\nsave all stacks now?\n"
                  << "1 - text files\n"
                  << "2 - binary files\n"
                  << "3 - both\n"
                  << "0 - cancel\n";

        const int destination = Input::readInt("save: ", 0, 3, "save mode");
        if (destination == 0)
            return;

        bool saved = true;
        if (destination == 1 || destination == 3)
            saved = saveAllText() && saved;
        if (destination == 2 || destination == 3)
            saved = saveAllBinary() && saved;

        if (!saved)
            return;

        try
        {
            if (destination == 1 || destination == 3)
                verifyText();
            if (destination == 2 || destination == 3)
                verifyBinary();
        }
        catch (const ExceptionFile& e)
        {
            menu_utils::printFileError(e);
        }
    }

    // Зацикливание программы: меню повторяется, пока не выбран выход
    void runStacks()
    {
        while (true)
        {
            std::cout << "\n=========== MAIN MENU ===========\n"
                      << "1 - stack of Monoblock (" << monoblocks_.size() << ")\n"
                      << "2 - stack of Laptop    (" << laptops_.size() << ")\n"
                      << "3 - stack of Tablet    (" << tablets_.size() << ")\n"
                      << "4 - save all stacks now\n"
                      << "0 - exit\n";

            const int choice = Input::readInt("choice: ", 0, 4, "menu item");
            if (choice == 0)
                break;

            switch (choice)
            {
            case 1: monoblocks_.run(); break;
            case 2: laptops_.run(); break;
            case 3: tablets_.run(); break;
            case 4: saveNow(); break;
            }
        }
    }

public:
    void run()
    {
        bool consoleOk = true;
        try
        {
            loadSource();
            runStacks();
        }
        catch (const ExceptionFile& e)
        {
            menu_utils::printFileError(e);
            consoleOk = false;
        }
        catch (const ExceptionVvod& e)
        {
            menu_utils::printVvodError(e);
        }
        catch (const ExceptionContainer& e)
        {
            menu_utils::printContainerError(e);
        }

        if (consoleOk)
        {
            try
            {
                saveOnExit();
            }
            catch (const ExceptionFile& e) { menu_utils::printFileError(e); }
            catch (const ExceptionVvod& e) { menu_utils::printVvodError(e); }
            catch (const ExceptionContainer& e) { menu_utils::printContainerError(e); }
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
