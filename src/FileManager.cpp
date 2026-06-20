#include "FileManager.h" // менеджер файлов

#include <fstream> // файлы
#include <iostream> // вывод

//FileManager::-реализуем метод  saveTasks, который ранее объявили внутри класса FileManager в заголовочном файле
bool FileManager::saveTasks(const std::string& filename, // имя файла
                            const std::vector<Task>& tasks) { // сохранение задач
    std::ofstream file(filename);//открываем файл
    if (!file.is_open()) {//проверка доступа файла
        return false;
    }

    for (const Task& task : tasks) {
        file << task.serialize() << "\n";// дергаем в метод task.serialize()
    }

    return true;
}

bool FileManager::loadTasks(const std::string& filename, // имя файла
                            std::vector<Task>& tasks) { // загрузка задач
    std::ifstream file(filename);//std::ifstream — поток входного файла
    if (!file.is_open()) {//проверка наличие файла
        std::ofstream createFile(filename);// создание файла
        return createFile.is_open();
    }

    tasks.clear();// сбрасывание вектора
    std::string line;
//std::getline(file, line)-отрезает кусок  текста до \n и  в line
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        try {
            tasks.push_back(Task::deserialize(line));
        } catch (const std::exception&) {
            std::cout << "Missing a line with incorrect data in the file.\n";
        }
    }

    return true;
}
