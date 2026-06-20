#include "TaskManager.h" // заголовочный файл менеджера задач

#include <algorithm> // алгоритмы (sort, remove_if)
#include <iostream> // вывод в консоль

TaskManager::TaskManager() : nextId(1) { // конструктор, стартовый id = 1
}

void TaskManager::addTask(const std::string& title,
                         const std::string& description,
                         int priority,
                         const std::string& deadline) { // метод добавления задачи
    tasks.emplace_back(nextId, title, description, priority, deadline, false); // создание объекта прямо внутри вектора
    ++nextId; // инкремент счетчика id для следующей задачи
}

void TaskManager::showAllTasks() const { // вывод всех задач
    if (tasks.empty()) { // если вектор пустой
        std::cout << "Task list is empty.\n"; // сообщение о пустоте
        return; // выход из метода
    }

    for (const Task& task : tasks) { // цикл по всем задачам по ссылке
        std::cout << task.toString() << "-------------------------\n"; // вывод задачи и разделителя
    }
}

void TaskManager::showCompletedTasks() const { // вывод выполненных задач
    bool found = false; // флаг наличия совпадений
    for (const Task& task : tasks) { // цикл по вектору
        if (task.isCompleted()) { // если задача выполнена
            std::cout << task.toString() << "-------------------------\n"; // вывод данных
            found = true; // фиксация находки
        }
    }

    if (!found) { // если ничего не нашли
        std::cout << "There are no completed tasks.\n"; // вывод уведомления
    }
}

void TaskManager::showUncompletedTasks() const { // вывод невыполненных задач
    bool found = false; // флаг наличия совпадений
    for (const Task& task : tasks) { // цикл по вектору
        if (!task.isCompleted()) { // если задача не выполнена
            std::cout << task.toString() << "-------------------------\n"; // вывод данных
            found = true; // фиксация находки
        }
    }

    if (!found) { // если невыполненных нет
        std::cout << "There are no incomplete tasks.\n"; // вывод уведомления
    }
}

Task* TaskManager::findTaskById(int id) { // поиск задачи по id (модифицируемый)
    for (Task& task : tasks) { // цикл по изменяемым задачам
        if (task.getId() == id) { // проверка совпадения id
            return &task; // возврат адреса задачи (указателя)
        }
    }
    return nullptr; // если не нашли — возвращаем нулевой указатель
}

const Task* TaskManager::findTaskById(int id) const { // поиск по id (константный)
    for (const Task& task : tasks) { // цикл по константным задачам
        if (task.getId() == id) { // проверка совпадения id
            return &task; // возврат константного указателя
        }
    }
    return nullptr; // возврат нуля, если не нашли
}

std::vector<Task> TaskManager::findTasksByTitle(const std::string& title) const { // поиск задач по названию
    std::vector<Task> foundTasks; // временный вектор результатов

    for (const Task& task : tasks) { // цикл по вектору задач
        if (task.getTitle().find(title) != std::string::npos) { // если подстрока найдена в названии
            foundTasks.push_back(task); // копируем задачу в результаты
        }
    }

    return foundTasks; // возврат списка найденных задач
}

bool TaskManager::editTask(int id,
                           const std::string& newTitle,
                           const std::string& newDescription,
                           int newPriority,
                           const std::string& newDeadline) { // редактирование задачи
    Task* task = findTaskById(id); // ищем задачу по id
    if (task == nullptr) { // если задача не существует
        return false; // сигнализируем о неудаче
    }

    task->setTitle(newTitle); // меняем название
    task->setDescription(newDescription); // меняем описание
    task->setPriority(newPriority); // меняем приоритет
    task->setDeadline(newDeadline); // меняем дедлайн
    return true; // успешное редактирование
}

bool TaskManager::deleteTask(int id) { // удаление задачи по id
    auto it = std::remove_if(tasks.begin(), tasks.end(), [id](const Task& task) { // логическое удаление/сдвиг элементов
        return task.getId() == id; // условие удаления
    });

    if (it == tasks.end()) { // если итератор дошел до конца — id не найден
        return false; // удалять было нечего
    }

    tasks.erase(it, tasks.end()); // физическое отсечение хвоста вектора
    return true; // успешное удаление
}

bool TaskManager::markTaskCompleted(int id) { // отметка выполнения по id
    Task* task = findTaskById(id); // ищем задачу
    if (task == nullptr) { // если нет такой задачи
        return false; // отмена операции
    }

    task->markCompleted(); // вызываем метод отметки у самой задачи
    return true; // успех
}

void TaskManager::sortByPriority() { // сортировка по приоритету
    std::sort(tasks.begin(), tasks.end(), [](const Task& first, const Task& second) { // вызов std::sort с лямбдой
        return first.getPriority() > second.getPriority(); // сортировка по убыванию (от высокого к низкому)
    });
}

void TaskManager::sortByDeadline() { // сортировка по дедлайну
    std::sort(tasks.begin(), tasks.end(), [](const Task& first, const Task& second) { // вызов std::sort с лямбдой
        return first.getDeadline() < second.getDeadline(); // сортировка по возрастанию даты (сначала близкие)
    });
}

const std::vector<Task>& TaskManager::getTasks() const { // геттер всего вектора задач
    return tasks; // возврат константной ссылки на вектор
}

void TaskManager::setTasks(const std::vector<Task>& newTasks) { // сеттер вектора задач
    tasks = newTasks; // глубокое копирование нового вектора
    updateNextId(); // пересчет автоинкремента id
}

void TaskManager::updateNextId() { // обновление счетчика id
    nextId = 1; // сброс в единицу
    for (const Task& task : tasks) { // пробег по всем задачам
        if (task.getId() >= nextId) { // если текущий id больше или равен счетчику
            nextId = task.getId() + 1; // сдвигаем счетчик на шаг вперед максимума
        }
    }
}