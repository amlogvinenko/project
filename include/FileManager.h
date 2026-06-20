#ifndef FILEMANAGER_H // защита
#define FILEMANAGER_H // защита

#include "Task.h" // задача

#include <string> // строка
#include <vector> // массив

class FileManager { // работа с файлами
public: // методы
    static bool saveTasks(const std::string& filename, // имя файла
                          const std::vector<Task>& tasks); // сохранение задач
    static bool loadTasks(const std::string& filename, // имя файла
                          std::vector<Task>& tasks); // загрузка задач
}; // конец класса

#endif // конец защиты
