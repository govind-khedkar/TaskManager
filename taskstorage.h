#ifndef TASKSTORAGE_H
#define TASKSTORAGE_H

#include <vector>
#include "task.h"
#include <QString>

class TaskStorage{
public:
    void saveTasks(const std::vector<Task> &tasks);
    void loadTasks(std::vector<Task> &tasks);
private:
    QString tasksFilePath() const;
};

#endif // TASKSTORAGE_H

