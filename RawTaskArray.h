#ifndef RAWTASKARRAY_H
#define RAWTASKARRAY_H

#include <string>
#include "Task.h"

void addTask(Task* tasks, int& size, int capacity, const std::string& desc);
void removeTask(Task* tasks, int& size, int id);
void listTasks(Task* tasks, int size);
void completeTaskById(Task* tasks, int size, int id);

#endif
