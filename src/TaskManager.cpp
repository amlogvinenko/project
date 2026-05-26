#include "TaskManager.h"

#include <algorithm>
#include <iostream>

TaskManager::TaskManager() : nextId(1) {
}

void TaskManager::addTask(const std::string& title,
                          const std::string& description,
                          int priority,
                          const std::string& deadline) {
    tasks.emplace_back(nextId, title, description, priority, deadline, false);
    ++nextId;
}

void TaskManager::showAllTasks() const {
    if (tasks.empty()) {
        std::cout << "Список задач пуст.\n";
        return;
    }

    for (const Task& task : tasks) {
        std::cout << task.toString() << "-------------------------\n";
    }
}

void TaskManager::showCompletedTasks() const {
    bool found = false;
    for (const Task& task : tasks) {
        if (task.isCompleted()) {
            std::cout << task.toString() << "-------------------------\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Выполненных задач нет.\n";
    }
}

void TaskManager::showUncompletedTasks() const {
    bool found = false;
    for (const Task& task : tasks) {
        if (!task.isCompleted()) {
            std::cout << task.toString() << "-------------------------\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Невыполненных задач нет.\n";
    }
}

Task* TaskManager::findTaskById(int id) {
    for (Task& task : tasks) {
        if (task.getId() == id) {
            return &task;
        }
    }
    return nullptr;
}

const Task* TaskManager::findTaskById(int id) const {
    for (const Task& task : tasks) {
        if (task.getId() == id) {
            return &task;
        }
    }
    return nullptr;
}

std::vector<Task> TaskManager::findTasksByTitle(const std::string& title) const {
    std::vector<Task> foundTasks;

    for (const Task& task : tasks) {
        if (task.getTitle().find(title) != std::string::npos) {
            foundTasks.push_back(task);
        }
    }

    return foundTasks;
}

bool TaskManager::editTask(int id,
                           const std::string& newTitle,
                           const std::string& newDescription,
                           int newPriority,
                           const std::string& newDeadline) {
    Task* task = findTaskById(id);
    if (task == nullptr) {
        return false;
    }

    task->setTitle(newTitle);
    task->setDescription(newDescription);
    task->setPriority(newPriority);
    task->setDeadline(newDeadline);
    return true;
}

bool TaskManager::deleteTask(int id) {
    auto it = std::remove_if(tasks.begin(), tasks.end(), [id](const Task& task) {
        return task.getId() == id;
    });

    if (it == tasks.end()) {
        return false;
    }

    tasks.erase(it, tasks.end());
    return true;
}

bool TaskManager::markTaskCompleted(int id) {
    Task* task = findTaskById(id);
    if (task == nullptr) {
        return false;
    }

    task->markCompleted();
    return true;
}

void TaskManager::sortByPriority() {
    std::sort(tasks.begin(), tasks.end(), [](const Task& first, const Task& second) {
        return first.getPriority() > second.getPriority();
    });
}

void TaskManager::sortByDeadline() {
    std::sort(tasks.begin(), tasks.end(), [](const Task& first, const Task& second) {
        return first.getDeadline() < second.getDeadline();
    });
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks;
}

void TaskManager::setTasks(const std::vector<Task>& newTasks) {
    tasks = newTasks;
    updateNextId();
}

void TaskManager::updateNextId() {
    nextId = 1;
    for (const Task& task : tasks) {
        if (task.getId() >= nextId) {
            nextId = task.getId() + 1;
        }
    }
}
