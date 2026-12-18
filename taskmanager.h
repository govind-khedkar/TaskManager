#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "task.h"
#include "taskstorage.h"
#include <vector>

class TaskManager{
public:
    void addTask(QString taskTitle);
    void makeTaskComplete(size_t taskIndex);
    void editTask(size_t taskIndex, QString newTitle);
    void deleteTask(size_t taskIndex);
    void loadTasks();
    const std::vector<Task>& getTasks() const;

private:
    std::vector<Task> taskList;
    TaskStorage taskStorage;
};

#endif // TASKMANAGER_H
