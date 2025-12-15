#include "RawTaskArray.h"
#include <iostream>

void completeTaskById(Task* tasks, int size, int id) {
    for (int i = 0; i < size; ++i) {
        if ((tasks + i)->getId() == id) {
            (tasks + i)->markCompleted();
            std::cout << "Task " << id << " marked completed.\n";
            return;
        }
    }
    std::cout << "Task with id " << id << " not found.\n";
}

void addTask(Task* tasks, int& size, int capacity, const std::string& desc) {
    static int nextId = 1;

    if (size >= capacity) {
        std::cout << "Task list is full.\n";
        return;
    }

    tasks[size] = Task(nextId, desc);
    ++size;
    ++nextId;
}

void removeTask(Task* tasks, int& size, int id) {
    int index = -1;

    for (int i = 0; i < size; ++i) {
        if (tasks[i].getId() == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        std::cout << "Task not found.\n";
        return;
    }

    for (int i = index; i < size - 1; ++i) {
        tasks[i] = tasks[i + 1];
    }

    --size;
    std::cout << "Task removed.\n";
}

void listTasks(Task* tasks, int size) {
    if (size == 0) {
        std::cout << "No tasks available.\n";
        return;
    }

    for (int i = 0; i < size; ++i) {
        std::cout << "ID: " << tasks[i].getId()
                  << " | " << (tasks[i].isCompleted() ? "[X] " : "[ ] ")
                  << tasks[i].getDescription() << "\n";
    }
}
