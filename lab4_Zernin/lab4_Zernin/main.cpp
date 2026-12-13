#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "String.h"
#include "VM.h"
#include "StationaryVM.h"
#include "Monoblock.h"
#include "PortableVM.h"
#include "Laptop.h"
#include "Tablet.h"
#include "Stack.h"

// ---------- ввод ----------

// Читает целое число из строки. Возвращает false, если ввод закончился.
static bool read_int(const char* prompt, int& value)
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
static bool input_object(T& obj)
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

// ---------- операции над стеком объектов типа T ----------

// Вывод: сначала сам шаблон (Stack::print), потом таблицей
template <typename T>
static void print_stack(Stack<T>& stack)
{
    if (stack.empty())
    {
        std::cout << "stack is empty" << std::endl;
        return;
    }
    stack.print();

    std::vector<VM*> items;
    stack.forEach([&items](T& obj) { items.push_back(&obj); });
    std::cout << std::endl;
    VM::printTable(items.data(), static_cast<int>(items.size()));
}

template <typename T>
static void add_element(Stack<T>& stack)
{
    T& obj = stack.emplace();                       // новый объект на вершине
    if (!input_object(obj))
        stack.remove(1);                            // ввод оборвался - убираем недозаполненный объект
    else
        std::cout << "added to the top of the stack" << std::endl;
}

template <typename T>
static bool ask_position(Stack<T>& stack, const char* prompt, int& pos)
{
    if (stack.empty())
    {
        std::cout << "stack is empty" << std::endl;
        return false;
    }
    print_stack(stack);
    if (!read_int(prompt, pos))
        return false;
    if (pos < 1 || pos > static_cast<int>(stack.size()))
    {
        std::cout << "no such position" << std::endl;
        return false;
    }
    return true;
}

template <typename T>
static void remove_element(Stack<T>& stack)
{
    int pos;
    if (ask_position(stack, "position to delete (1 = top): ", pos))
    {
        stack.remove(static_cast<unsigned>(pos));
        std::cout << "deleted" << std::endl;
    }
}

template <typename T>
static void edit_element(Stack<T>& stack)
{
    int pos;
    if (ask_position(stack, "position to edit: ", pos))
    {
        std::cout << "re-enter all fields:" << std::endl;
        input_object(stack.at(static_cast<unsigned>(pos)));
    }
}

static bool same_string(const String& a, const String& b)
{
    return !(a < b) && !(b < a);
}

// Находит все элементы, подходящие под pred, и показывает их позиции и таблицу
template <typename T, typename Pred>
static void show_found(Stack<T>& stack, Pred pred)
{
    std::vector<VM*> found;
    std::vector<unsigned> positions;

    unsigned pos = stack.find(pred);
    while (pos != 0)
    {
        positions.push_back(pos);
        found.push_back(&stack.at(pos));
        pos = stack.find(pred, pos + 1);            // ищем дальше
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

template <typename T>
static void search_element(Stack<T>& stack)
{
    if (stack.empty())
    {
        std::cout << "stack is empty" << std::endl;
        return;
    }

    std::cout << "\nsearch by: 1 - brand, 2 - year" << std::endl;
    int mode;
    if (!read_int("choice: ", mode))
        return;

    if (mode == 1)
    {
        std::cout << "brand: ";
        String brand;
        std::cin >> brand;
        if (!std::cin)
            return;
        show_found(stack, [&brand](const T& obj) { return same_string(obj.getBrand(), brand); });
    }
    else if (mode == 2)
    {
        int year;
        if (!read_int("year: ", year))
            return;
        show_found(stack, [year](const T& obj) { return obj.getYear() == year; });
    }
    else
        std::cout << "no such mode" << std::endl;
}

// ---------- меню одного стека (цикл до выбора выхода) ----------

template <typename T>
static void stack_menu(Stack<T>& stack, const char* name)
{
    while (true)
    {
        std::cout << "\n===== Stack<" << name << "> (elements: " << stack.size() << ") =====\n"
                  << "1 - add element (push)\n"
                  << "2 - delete element (any position)\n"
                  << "3 - print stack\n"
                  << "4 - search element\n"
                  << "5 - edit element\n"
                  << "0 - back\n";
        int choice;
        if (!read_int("choice: ", choice) || choice == 0)
            return;

        switch (choice)
        {
        case 1: add_element(stack); break;
        case 2: remove_element(stack); break;
        case 3: std::cout << std::endl; print_stack(stack); break;
        case 4: search_element(stack); break;
        case 5: edit_element(stack); break;
        default: std::cout << "no such item" << std::endl;
        }
    }
}

int main()
{
    // Свой стек для каждого класса нижнего уровня иерархии
    Stack<Monoblock> monoblocks;
    Stack<Laptop> laptops;
    Stack<Tablet> tablets;

    // Зацикливание программы: главное меню повторяется, пока не выбран выход
    while (true)
    {
        std::cout << "\n=========== MAIN MENU ===========\n"
                  << "1 - stack of Monoblock (" << monoblocks.size() << ")\n"
                  << "2 - stack of Laptop    (" << laptops.size() << ")\n"
                  << "3 - stack of Tablet    (" << tablets.size() << ")\n"
                  << "0 - exit\n";
        int choice;
        if (!read_int("choice: ", choice) || choice == 0)
            break;

        switch (choice)
        {
        case 1: stack_menu(monoblocks, "Monoblock"); break;
        case 2: stack_menu(laptops, "Laptop"); break;
        case 3: stack_menu(tablets, "Tablet"); break;
        default: std::cout << "no such item" << std::endl;
        }
    }

    // Очищаем стеки (деструкторы объектов вызываются здесь) и смотрим счётчики
    std::cout << std::endl << "--- deleting all objects ---" << std::endl;
    tablets.clear();
    laptops.clear();
    monoblocks.clear();

    std::cout << "created:   " << VM::getCreated() << std::endl;
    std::cout << "destroyed: " << VM::getDestroyed() << std::endl;
    std::cout << "alive:     " << VM::getAlive() << std::endl;
    return 0;
}
