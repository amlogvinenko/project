#include "FileManager.h"

#include <fstream>
#include <iostream>

bool FileManager::saveTasks(const std::string& filename, const std::vector<Task>& tasks) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (const Task& task : tasks) {
        file << task.serialize() << "\n";
    }

    return true;
}

bool FileManager::loadTasks(const std::string& filename, std::vector<Task>& tasks) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::ofstream createFile(filename);
        return createFile.is_open();
    }

    tasks.clear();
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        try {
            tasks.push_back(Task::deserialize(line));
        } catch (const std::exception&) {
            std::cout << "Пропущена строка с некорректными данными в файле.\n";
        }
    }

    return true;
}
