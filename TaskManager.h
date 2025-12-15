#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <memory>
#include <string>
#include "Task.h"

class TaskManager {
private:
    std::unique_ptr<Task[]> tasks;
    int size;
    int capacity;
    int nextId;

public:
    TaskManager(int Initialcapacity);

    void addTask(const std::string& desc);
    void removeTask(int id);
    void completeTask(int id);
    void listTasks() const;
};

#endif
