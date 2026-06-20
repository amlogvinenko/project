#ifndef TASK_H // защита
#define TASK_H // защита

#include <string> // строки

class Task { // класс задачи
private: // закрытая часть
    int id; // id
    std::string title; // название
    std::string description; // описание
    int priority; // приоритет
    std::string deadline; // дедлайн
    bool completed; // выполнено

public: // открытая часть
    Task(); // пустой конструктор
    Task(int id, // id
         const std::string& title, // название
         const std::string& description, // описание
         int priority, // приоритет
         const std::string& deadline, // дедлайн
         bool completed = false); // статус

    int getId() const; // получить id
    const std::string& getTitle() const; // получить название
    const std::string& getDescription() const; // получить описание
    int getPriority() const; // получить приоритет
    const std::string& getDeadline() const; // получить дедлайн
    bool isCompleted() const; // проверить статус

    void setId(int newId); // задать id
    void setTitle(const std::string& newTitle); // задать название
    void setDescription(const std::string& newDescription); // задать описание
    void setPriority(int newPriority); // задать приоритет
    void setDeadline(const std::string& newDeadline); // задать дедлайн
    void setCompleted(bool newCompleted); // задать статус

    void markCompleted(); // отметить
    std::string toString() const; // в строку
    std::string serialize() const; // для файла

    static Task deserialize(const std::string& line); // из строки
    static std::string priorityToString(int priority); // приоритет в текст
}; // конец класса

#endif // конец защиты
