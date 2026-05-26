#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"

#include <string>
#include <vector>

class TaskManager {
private:
    std::vector<Task> tasks;
    int nextId;

public:
    TaskManager();

    void addTask(const std::string& title,
                 const std::string& description,
                 int priority,
                 const std::string& deadline);
    void showAllTasks() const;
    void showCompletedTasks() const;
    void showUncompletedTasks() const;
    Task* findTaskById(int id);
    const Task* findTaskById(int id) const;
    std::vector<Task> findTasksByTitle(const std::string& title) const;
    bool editTask(int id,
                  const std::string& newTitle,
                  const std::string& newDescription,
                  int newPriority,
                  const std::string& newDeadline);
    bool deleteTask(int id);
    bool markTaskCompleted(int id);
    void sortByPriority();
    void sortByDeadline();
    const std::vector<Task>& getTasks() const;
    void setTasks(const std::vector<Task>& newTasks);
    void updateNextId();
};

#endif
