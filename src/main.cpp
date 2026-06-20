#include "Menu.h"// подключение меню

#include <clocale>// работа с локалью
#include <cstdlib>// системные команды
#include <iostream>// ввод-вывод

int main() {// главная функция
    std::setlocale(LC_ALL, "");// настройка локали
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif
    Menu menu;// создание меню
    menu.run();// запуск меню
    return 0;// успешное завершение
}