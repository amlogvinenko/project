#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"

#include <string>
#include <vector>

class TaskManager {
private:
    std::vector<Task> tasks;
    int nextId;//свободный id

public:
    TaskManager();//конструктор, который создаёт объект TaskManager

    void addTask(const std::string& title,//название
                 const std::string& description,//описание
                 int priority,// приоритет
                 const std::string& deadline);//срок
    void showAllTasks() const;// все задачи
    void showCompletedTasks() const;// выполененый задачи
    void showUncompletedTasks() const;//невыполненый задачи
    Task* findTaskById(int id);// поиск по id
    const Task* findTaskById(int id) const;// поиск по id (для чтения)
    std::vector<Task> findTasksByTitle(const std::string& title) const;// поиск по названию
    bool editTask(int id,// id задачи
                  const std::string& newTitle,// новое название
                  const std::string& newDescription,// новое описание
                  int newPriority,// новый приоритет
                  const std::string& newDeadline);// новый срок
    bool deleteTask(int id);// удаление задачи
    bool markTaskCompleted(int id);// отметить как выполненную
    void sortByPriority();// сортировка по приоритету
    void sortByDeadline();// сортировка по сроку
    const std::vector<Task>& getTasks() const;// получить список задач
    void setTasks(const std::vector<Task>& newTasks);// задать список задач
    void updateNextId();// обновить следующий id
};

#endif
