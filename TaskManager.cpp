#include "TaskManager.h"
#include <iostream>

TaskManager::TaskManager(int InitialCapacity)
    : size(0), capacity(InitialCapacity), nextId(1) {
    tasks = std::make_unique<Task[]>(InitialCapacity);
}

void TaskManager::addTask(const std::string& desc) {
    if (size >= capacity) {
        std::cout << "Task list is full.\n";
        return;
    }
    tasks[size++] = Task(nextId++, desc);
}

void TaskManager::removeTask(int id) {
    for (int i = 0; i < size; ++i) {
        if (tasks[i].getId() == id) {
            for (int j = i; j < size - 1; ++j) {
                tasks[j] = tasks[j + 1];
            }
            --size;
            return;
        }
    }
    std::cout << "Unable to complete task.\n";
}

void TaskManager::completeTask(int id) {
    for (int i = 0; i < size; ++i) {
        if (tasks[i].getId() == id) {
            tasks[i].markCompleted();
            return;
        }
    }
    std::cout << "Unable to complete task.\n";
}

void TaskManager::listTasks() const {
    for (int i = 0; i < size; ++i) {
        std::cout << "ID: " << tasks[i].getId()
                  << " | " << (tasks[i].isCompleted() ? "[X] " : "[ ] ")
                  << tasks[i].getDescription() << "\n";
    }
}
