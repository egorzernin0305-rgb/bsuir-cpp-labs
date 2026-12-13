#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "Menu.h"

int main()
{
#ifdef _WIN32
    // Консоль Visual Studio по умолчанию работает в CP866,
    // а проверка имён рассчитана на UTF-8/CP1251.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    MainMenu menu;
    menu.run();
    return 0;
}
