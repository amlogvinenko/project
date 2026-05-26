#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Task.h"

#include <string>
#include <vector>

class FileManager {
public:
    static bool saveTasks(const std::string& filename, const std::vector<Task>& tasks);
    static bool loadTasks(const std::string& filename, std::vector<Task>& tasks);
};

#endif
