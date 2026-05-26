#include "Menu.h"
#include "FileManager.h"

#include <iostream>
#include <limits>
#include <vector>

Menu::Menu(const std::string& filename) : filename(filename) {
}

void Menu::run() {
    load();

    bool isRunning = true;
    while (isRunning) {
        showMainMenu();

        int choice = -1;
        std::cout << "Введите пункт меню: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: нужно ввести число.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        isRunning = handleUserChoice(choice);
    }
}

void Menu::showMainMenu() const {
    std::cout << "\n===== Менеджер задач =====\n"
              << "1. Добавить задачу\n"
              << "2. Показать все задачи\n"
              << "3. Показать выполненные задачи\n"
              << "4. Показать невыполненные задачи\n"
              << "5. Найти задачу\n"
              << "6. Изменить задачу\n"
              << "7. Удалить задачу\n"
              << "8. Отметить задачу выполненной\n"
              << "9. Отсортировать задачи по приоритету\n"
              << "10. Отсортировать задачи по сроку\n"
              << "11. Сохранить задачи\n"
              << "0. Выход\n";
}

bool Menu::handleUserChoice(int choice) {
    switch (choice) {
        case 1:
            inputTask();
            break;
        case 2:
            manager.showAllTasks();
            break;
        case 3:
            manager.showCompletedTasks();
            break;
        case 4:
            manager.showUncompletedTasks();
            break;
        case 5:
            searchTask();
            break;
        case 6:
            editTask();
            break;
        case 7:
            deleteTask();
            break;
        case 8:
            completeTask();
            break;
        case 9:
            manager.sortByPriority();
            std::cout << "Задачи отсортированы по приоритету.\n";
            break;
        case 10:
            manager.sortByDeadline();
            std::cout << "Задачи отсортированы по сроку.\n";
            break;
        case 11:
            save();
            break;
        case 0: {
            char answer = 'n';
            std::cout << "Сохранить задачи перед выходом? (y/n): ";
            std::cin >> answer;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (answer == 'y' || answer == 'Y' || answer == 'д' || answer == 'Д') {
                save();
            }
            std::cout << "Работа программы завершена.\n";
            return false;
        }
        default:
            std::cout << "Неверный пункт меню.\n";
            break;
    }

    return true;
}

void Menu::inputTask() {
    std::string title;
    std::string description;
    std::string deadline;
    int priority = 1;

    std::cout << "Введите название задачи: ";
    std::getline(std::cin, title);

    std::cout << "Введите описание задачи: ";
    std::getline(std::cin, description);

    std::cout << "Введите приоритет (1 - низкий, 2 - средний, 3 - высокий): ";
    std::cin >> priority;

    if (std::cin.fail() || priority < 1 || priority > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Некорректный приоритет. Установлено значение 1.\n";
        priority = 1;
    } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Введите срок выполнения (например, 2026-05-30): ";
    std::getline(std::cin, deadline);

    manager.addTask(title, description, priority, deadline);
    std::cout << "Задача успешно добавлена.\n";
}

void Menu::editTask() {
    int id = 0;
    std::cout << "Введите ID задачи для изменения: ";
    std::cin >> id;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести число.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string title;
    std::string description;
    std::string deadline;
    int priority = 1;

    std::cout << "Введите новое название: ";
    std::getline(std::cin, title);
    std::cout << "Введите новое описание: ";
    std::getline(std::cin, description);
    std::cout << "Введите новый приоритет (1 - низкий, 2 - средний, 3 - высокий): ";
    std::cin >> priority;

    if (std::cin.fail() || priority < 1 || priority > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Некорректный приоритет.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Введите новый срок выполнения: ";
    std::getline(std::cin, deadline);

    if (manager.editTask(id, title, description, priority, deadline)) {
        std::cout << "Задача успешно изменена.\n";
    } else {
        std::cout << "Задача с таким ID не найдена.\n";
    }
}

void Menu::deleteTask() {
    int id = 0;
    std::cout << "Введите ID задачи для удаления: ";
    std::cin >> id;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести число.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (manager.deleteTask(id)) {
        std::cout << "Задача успешно удалена.\n";
    } else {
        std::cout << "Задача с таким ID не найдена.\n";
    }
}

void Menu::completeTask() {
    int id = 0;
    std::cout << "Введите ID задачи: ";
    std::cin >> id;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести число.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (manager.markTaskCompleted(id)) {
        std::cout << "Задача отмечена как выполненная.\n";
    } else {
        std::cout << "Задача с таким ID не найдена.\n";
    }
}

void Menu::searchTask() const {
    int option = 0;
    std::cout << "1. Поиск по ID\n"
              << "2. Поиск по названию\n"
              << "Выберите вариант: ";
    std::cin >> option;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести число.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (option == 1) {
        int id = 0;
        std::cout << "Введите ID: ";
        std::cin >> id;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: нужно ввести число.\n";
            return;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const Task* task = manager.findTaskById(id);
        if (task != nullptr) {
            std::cout << task->toString();
        } else {
            std::cout << "Задача не найдена.\n";
        }
    } else if (option == 2) {
        std::string title;
        std::cout << "Введите часть названия: ";
        std::getline(std::cin, title);

        std::vector<Task> foundTasks = manager.findTasksByTitle(title);
        if (foundTasks.empty()) {
            std::cout << "Совпадений не найдено.\n";
        } else {
            for (const Task& task : foundTasks) {
                std::cout << task.toString() << "-------------------------\n";
            }
        }
    } else {
        std::cout << "Неверный вариант поиска.\n";
    }
}

void Menu::save() const {
    if (FileManager::saveTasks(filename, manager.getTasks())) {
        std::cout << "Задачи успешно сохранены в файл.\n";
    } else {
        std::cout << "Не удалось сохранить задачи.\n";
    }
}

void Menu::load() {
    std::vector<Task> tasks;
    if (FileManager::loadTasks(filename, tasks)) {
        manager.setTasks(tasks);
        std::cout << "Задачи загружены из файла.\n";
    } else {
        std::cout << "Не удалось загрузить файл задач.\n";
    }
}
