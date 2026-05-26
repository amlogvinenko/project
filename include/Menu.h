#ifndef MENU_H
#define MENU_H

#include "TaskManager.h"

#include <string>

class Menu {
private:
    TaskManager manager;
    std::string filename;

public:
    explicit Menu(const std::string& filename = "data/tasks.txt");

    void run();
    void showMainMenu() const;
    bool handleUserChoice(int choice);
    void inputTask();
    void editTask();
    void deleteTask();
    void completeTask();
    void searchTask() const;
    void save() const;
    void load();
};

#endif
