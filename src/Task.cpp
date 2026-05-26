#include "Task.h"

#include <sstream>
#include <stdexcept>
#include <vector>

Task::Task() : id(0), priority(1), completed(false) {
}

Task::Task(int id,
           const std::string& title,
           const std::string& description,
           int priority,
           const std::string& deadline,
           bool completed)
    : id(id),
      title(title),
      description(description),
      priority(priority),
      deadline(deadline),
      completed(completed) {
}

int Task::getId() const {
    return id;
}

const std::string& Task::getTitle() const {
    return title;
}

const std::string& Task::getDescription() const {
    return description;
}

int Task::getPriority() const {
    return priority;
}

const std::string& Task::getDeadline() const {
    return deadline;
}

bool Task::isCompleted() const {
    return completed;
}

void Task::setId(int newId) {
    id = newId;
}

void Task::setTitle(const std::string& newTitle) {
    title = newTitle;
}

void Task::setDescription(const std::string& newDescription) {
    description = newDescription;
}

void Task::setPriority(int newPriority) {
    if (newPriority >= 1 && newPriority <= 3) {
        priority = newPriority;
    }
}

void Task::setDeadline(const std::string& newDeadline) {
    deadline = newDeadline;
}

void Task::setCompleted(bool newCompleted) {
    completed = newCompleted;
}

void Task::markCompleted() {
    completed = true;
}

std::string Task::toString() const {
    std::ostringstream output;
    output << "ID: " << id << "\n"
           << "Название: " << title << "\n"
           << "Описание: " << description << "\n"
           << "Приоритет: " << priorityToString(priority) << "\n"
           << "Срок: " << deadline << "\n"
           << "Статус: " << (completed ? "выполнена" : "не выполнена") << "\n";
    return output.str();
}

std::string Task::serialize() const {
    std::ostringstream output;
    output << id << "|"
           << title << "|"
           << description << "|"
           << priority << "|"
           << deadline << "|"
           << (completed ? 1 : 0);
    return output.str();
}

Task Task::deserialize(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;

    while (std::getline(stream, part, '|')) {
        parts.push_back(part);
    }

    if (parts.size() != 6) {
        throw std::runtime_error("Некорректный формат строки задачи.");
    }

    return Task(
        std::stoi(parts[0]),
        parts[1],
        parts[2],
        std::stoi(parts[3]),
        parts[4],
        parts[5] == "1");
}

std::string Task::priorityToString(int priority) {
    if (priority == 1) {
        return "низкий";
    }
    if (priority == 2) {
        return "средний";
    }
    if (priority == 3) {
        return "высокий";
    }
    return "неизвестный";
}
