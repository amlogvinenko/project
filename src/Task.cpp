#include "Task.h"

#include <sstream>
#include <stdexcept>
#include <vector>

Task::Task() : id(0), priority(1), completed(false) {
}

Task::Task(int id, // конструктор с параметрами, прием id
           const std::string& title, // прием названия по ссылке
           const std::string& description, // прием описания по ссылке
           int priority, // прием приоритета задачи
           const std::string& deadline, // прием срока выполнения
           bool completed) // прием статуса выполнения
    : id(id), // запись аргумента id в поле класса
      title(title), // запись названия в поле класса
      description(description), // запись описания в поле класса
      priority(priority), // запись приоритета в поле класса
      deadline(deadline), // запись срока в поле класса
      completed(completed) { // запись статуса и открытие тела
} // пустое тело конструктора

int Task::getId() const { // геттер id (константный)
    return id; // возврат значения id
}

const std::string& Task::getTitle() const { // геттер названия (без копирования)
    return title; // возврат названия
}

const std::string& Task::getDescription() const { // геттер описания (по ссылке)
    return description; // возврат описания
}

int Task::getPriority() const { // геттер приоритета
    return priority; // возврат приоритета
}

const std::string& Task::getDeadline() const { // геттер срока (по ссылке)
    return deadline; // возврат дедлайна
}

bool Task::isCompleted() const { // геттер статуса выполнения
    return completed; // возврат флага готовности
}

void Task::setId(int newId) { // сеттер id
    id = newId; // перезапись id
}

void Task::setTitle(const std::string& newTitle) { // сеттер названия
    title = newTitle; // перезапись названия
}

void Task::setDescription(const std::string& newDescription) { // сеттер описания
    description = newDescription; // перезапись описания
}

void Task::setPriority(int newPriority) { // сеттер приоритета
    if (newPriority >= 1 && newPriority <= 3) { // валидация: диапазон от 1 до 3
        priority = newPriority; // запись, если число корректно
    } // если некорректно — старый приоритет не изменится
}

void Task::setDeadline(const std::string& newDeadline) { // сеттер срока
    deadline = newDeadline; // перезапись дедлайна
}

void Task::setCompleted(bool newCompleted) { // сеттер статуса
    completed = newCompleted; // перезапись статуса
}

void Task::markCompleted() {
    completed = true;
}

std::string Task::toString() const { // красивый вывод задачи
    std::ostringstream output; // строковый поток вывода
    output << "ID: " << id << "\n" // пишем id
           << "Title: " << title << "\n" // пишем название
           << "Description: " << description << "\n" // пишем описание
           << "Priority: " << priorityToString(priority) << "\n" // пишем текст приоритета
           << "Deadline: " << deadline << "\n" // пишем дедлайн
           << "Status: " << (completed ? "completed" : "incomplete") << "\n"; // тернарник для статуса
    return output.str(); // конвертируем поток в обычную строку
}

std::string Task::serialize() const { // перевод задачи в формат для файла
    std::ostringstream output; // строковый поток
    output << id << "|" // пишем id и разделитель
           << title << "|" // пишем название и разделитель
           << description << "|" // пишем описание и разделитель
           << priority << "|" // пишем числовой приоритет
           << deadline << "|" // пишем дедлайн
           << (completed ? 1 : 0); // пишем 1 (если готова) или 0
    return output.str(); // возврат строки для записи в файл
}

Task Task::deserialize(const std::string& line) { // сборка задачи из строки файла
    std::vector<std::string> parts; // вектор для хранения кусочков строки
    std::stringstream stream(line); // поток для чтения строки
    std::string part; // временная переменная для кусочка

    while (std::getline(stream, part, '|')) { // режем строку по разделителю '|'
        parts.push_back(part); // складываем кусочки в вектор
    }

    if (parts.size() != 6) { // если полей не ровно 6 — файл поврежден
        throw std::runtime_error("Incorrect task string format."); // кидаем исключение (ошибку)
    }

    return Task( // вызываем конструктор и возвращаем собранную задачу
        std::stoi(parts[0]), // конвертируем строку в int для ID
        parts[1], // название
        parts[2], // описание
        std::stoi(parts[3]), // конвертируем строку в int для приоритета
        parts[4], // дедлайн
        parts[5] == "1" // если в конце "1" — ставим true, иначе false
    );
}

std::string Task::priorityToString(int priority) { // перевод цифры приоритета в текст
    if (priority == 1) { // если единица
        return "low"; // возвращаем слово
    }
    if (priority == 2) { // если двойка
        return "medium"; // возвращаем слово
    }
    if (priority == 3) { // если тройка
        return "high"; // возвращаем слово
    }
    return "unknown"; // заглушка для некорректных чисел
}