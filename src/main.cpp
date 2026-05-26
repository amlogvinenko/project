#include "Menu.h"

#include <clocale>
#include <cstdlib>
#include <iostream>

int main() {
    std::setlocale(LC_ALL, "");

#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif

    Menu menu;
    menu.run();
    return 0;
}
