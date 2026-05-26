#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    int id;
    std::string title;
    std::string description;
    int priority;
    std::string deadline;
    bool completed;

public:
    Task();
    Task(int id,
         const std::string& title,
         const std::string& description,
         int priority,
         const std::string& deadline,
         bool completed = false);

    int getId() const;
    const std::string& getTitle() const;
    const std::string& getDescription() const;
    int getPriority() const;
    const std::string& getDeadline() const;
    bool isCompleted() const;

    void setId(int newId);
    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDescription);
    void setPriority(int newPriority);
    void setDeadline(const std::string& newDeadline);
    void setCompleted(bool newCompleted);

    void markCompleted();
    std::string toString() const;
    std::string serialize() const;

    static Task deserialize(const std::string& line);
    static std::string priorityToString(int priority);
};

#endif
