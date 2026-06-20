#include "Menu.h"
#include "FileManager.h"

#include <iostream> // ввод, вывод
#include <limits>   // очистка лишнего ввода
#include <vector>   // работа со списками

// Menu::-конструктор для класса Menu
Menu::Menu(const std::string& filename) : filename(filename) {
}

void Menu::run() { // Menu::-принадлежит классу Menu
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif
    load(); // cчитывает задачи

    bool isRunning = true;
    while (isRunning) {
        showMainMenu(); // выводит список команд

        int choice = -1;
        std::cout << "Enter menu option: ";
        std::cin >> choice;

        if (std::cin.fail()) { // проверка не сломался ли вывод
            std::cin.clear(); // очистка консоли
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
            std::cout << "Error: You must enter a number.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        isRunning = handleUserChoice(choice);
    }
}

void Menu::showMainMenu() const {
    std::cout << "\n===== Task Manager =====\n"
              << "1. Add task\n"
              << "2. Show all tasks\n"
              << "3. Show completed tasks\n"
              << "4. Show incomplete tasks\n"
              << "5. Find task\n"
              << "6. Edit task\n"
              << "7. Delete task\n"
              << "8. Mark task as completed\n"
              << "9. Sort tasks by priority\n"
              << "10. Sort tasks by deadline\n"
              << "11. Save tasks\n"
              << "0. Exit\n";
}

bool Menu::handleUserChoice(int choice) { // обработка выбора пользователя
    switch (choice) { // развилка по пунктам меню
        case 1:
            inputTask(); // ввод новой задачи
            break;
        case 2:
            manager.showAllTasks(); // показать все задачи
            break;
        case 3:
            manager.showCompletedTasks(); // показать выполненные
            break;
        case 4:
            manager.showUncompletedTasks(); // показать невыполненные
            break;
        case 5:
            searchTask(); // поиск задачи
            break;
        case 6:
            editTask(); // редактирование задачи
            break;
        case 7:
            deleteTask(); // удаление задачи
            break;
        case 8:
            completeTask(); // отметить выполнение
            break;
        case 9:
            manager.sortByPriority(); // сортировка по приоритету
            std::cout << "Tasks sorted by priority.\n";
            break;
        case 10:
            manager.sortByDeadline(); // sorting по дедлайну
            std::cout << "Tasks sorted by deadline.\n";
            break;
        case 11:
            save(); // ручное сохранение
            break;
        case 0: { // выход из программы
            char answer = 'n'; // переменная ответа
            std::cout << "Save tasks before exiting? (y/n): "; // запрос на сохранение
            std::cin >> answer; // чтение ответа
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
            if (answer == 'y' || answer == 'Y') { // проверка согласия
                save(); // сохранение данных
            }
            std::cout << "Program terminated.\n"; // сообщение о выходе
            return false; // сигнал остановки цикла
        }
        default:
            std::cout << "Invalid menu option.\n"; // обработка некорректного числа
            break;
    }

    return true; // продолжение работы цикла
}

void Menu::inputTask() { // добавление задачи
    std::string title; // название
    std::string description; // описание
    std::string deadline; // срок
    int priority = 1; // приоритет по умолчанию

    std::cout << "Enter task title: "; // запрос названия
    std::getline(std::cin, title); // чтение названия

    std::cout << "Enter task description: "; // запрос описания
    std::getline(std::cin, description); // чтение описания

    std::cout << "Enter priority (1 - low, 2 - medium, 3 - high): "; // запрос приоритета
    std::cin >> priority; // чтение приоритета

    if (std::cin.fail() || priority < 1 || priority > 3) { // проверка валидности
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Invalid priority. Default value 1 has been set.\n"; // предупреждение
        priority = 1; // сброс в дефолт
    } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода
    }

    std::cout << "Enter deadline (e.g., 2026-05-30): "; // запрос срока
    std::getline(std::cin, deadline); // чтение срока

    manager.addTask(title, description, priority, deadline); // создание задачи
    std::cout << "Task added successfully.\n"; // сообщение об успехе
}

void Menu::editTask() {
    int id = 0; // переменная id
    std::cout << "Enter task ID to edit: "; // запрос id
    std::cin >> id; // чтение id

    if (std::cin.fail()) { // проверка ввода id
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Error: You must enter a number.\n"; // вывод ошибки
        return; // выход из метода
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода

    std::string title; // новое название
    std::string description; // новое описание
    std::string deadline; // новый срок
    int priority = 1; // новый приоритет

    std::cout << "Enter new title: "; // запрос названия
    std::getline(std::cin, title); // чтение названия
    std::cout << "Enter new description: "; // запрос описания
    std::getline(std::cin, description); // чтение описания
    std::cout << "Enter new priority (1 - low, 2 - medium, 3 - high): "; // запрос приоритета
    std::cin >> priority; // чтение приоритета

    if (std::cin.fail() || priority < 1 || priority > 3) { // проверка валидности
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Invalid priority.\n"; // вывод ошибки
        return; // выход из метода
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода
    std::cout << "Enter new deadline: "; // запрос срока
    std::getline(std::cin, deadline); // чтение срока

    if (manager.editTask(id, title, description, priority, deadline)) { // попытка изменения
        std::cout << "Task updated successfully.\n"; // сообщение об успехе
    } else {
        std::cout << "Task with that ID not found.\n"; // если id не существует
    }
}

void Menu::deleteTask() { // удаление задачи
    int id = 0; // переменная id
    std::cout << "Enter task ID to delete: "; // запрос id
    std::cin >> id; // чтение id

    if (std::cin.fail()) { // проверка ввода id
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Error: You must enter a number.\n"; // вывод ошибки
        return; // выход из метода
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода

    if (manager.deleteTask(id)) { // попытка удаления задачи
        std::cout << "Task deleted successfully.\n"; // сообщение об успехе
    } else {
        std::cout << "Task with that ID not found.\n"; // если id не существует
    }
}

void Menu::completeTask() { // отметка выполнения задачи
    int id = 0; // переменная id
    std::cout << "Enter task ID: "; // запрос id
    std::cin >> id; // чтение id

    if (std::cin.fail()) { // проверка ввода id
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Error: You must enter a number.\n"; // вывод ошибки
        return; // выход из метода
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода

    if (manager.markTaskCompleted(id)) { // фиксация выполнения задачи
        std::cout << "Task marked as completed.\n"; // сообщение об успехе
    } else {
        std::cout << "Task with that ID not found.\n"; // если id не существует
    }
}

void Menu::searchTask() const { // поиск задач (константный метод)
    int option = 0; // вариант поиска
    std::cout << "1. Search by ID\n"
              << "2. Search by title\n"
              << "Choose an option: "; // вывод подменю
    std::cin >> option; // чтение варианта

    if (std::cin.fail()) { // проверка ввода варианта
        std::cin.clear(); // сброс ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
        std::cout << "Error: You must enter a number.\n"; // вывод ошибки
        return; // выход из метода
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода

    if (option == 1) { // выбран поиск по id
        int id = 0; // переменная id
        std::cout << "Enter ID: "; // запрос id
        std::cin >> id; // чтение id

        if (std::cin.fail()) { // проверка ввода id
            std::cin.clear(); // сброс ошибки
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
            std::cout << "Error: You must enter a number.\n"; // вывод ошибки
            return; // выход из метода
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка после ввода
        const Task* task = manager.findTaskById(id); // поиск задачи по id
        if (task != nullptr) { // если задача найдена
            std::cout << task->toString(); // вывод данных задачи
        } else {
            std::cout << "Task not found.\n"; // если указан несуществующий id
        }
    } else if (option == 2) { // выбран поиск по названию
        std::string title; // строка для поиска
        std::cout << "Enter part of the title: "; // запрос текста
        std::getline(std::cin, title); // чтение строки поиска

        std::vector<Task> foundTasks = manager.findTasksByTitle(title); // поиск совпадений
        if (foundTasks.empty()) { // если совпадений нет
            std::cout << "No matches found.\n"; // вывод уведомления
        } else {
            for (const Task& task : foundTasks) { // цикл по найденным задачам
                std::cout << task.toString() << "-------------------------\n"; // вывод каждой задачи
            }
        }
    } else {
        std::cout << "Invalid search option.\n"; // обработка некорректной цифры
    }
}

void Menu::save() const { // сохранение данных (константный метод)
    if (FileManager::saveTasks(filename, manager.getTasks())) { // вызов записи в файл
        std::cout << "Tasks saved to file successfully.\n"; // сообщение об успехе
    } else {
        std::cout << "Failed to save tasks.\n"; // ошибка файловой системы
    }
}

void Menu::load() { // загрузка данных из файла
    std::vector<Task> tasks; // временный вектор для считывания
    if (FileManager::loadTasks(filename, tasks)) { // вызов чтения из файла
        manager.setTasks(tasks); // передача считанных задач в менеджер
        std::cout << "Tasks loaded from file.\n"; // сообщение об успехе
    } else {
        std::cout << "Failed to load task file.\n"; // ошибка чтения файла
    }
}