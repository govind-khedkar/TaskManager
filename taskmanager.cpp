#include "taskmanager.h"



const std::vector<Task>& TaskManager::getTasks() const{
    return taskList;
}

void TaskManager::loadTasks(){
    taskStorage.loadTasks(taskList);
}

void TaskManager::addTask(QString taskTitle){
    if(taskTitle.trimmed().isEmpty()){
       return;
    }

    Task task;
    task.title = taskTitle;
    taskList.push_back(task);
    taskStorage.saveTasks(taskList);
}


void TaskManager::makeTaskComplete(size_t taskIndex) {
    if(taskIndex >= taskList.size()){
        return;
    }

    Task &task = taskList[taskIndex];
    task.completed = !task.completed;
    taskStorage.saveTasks(taskList);
}


void TaskManager::editTask(size_t taskIndex, QString newTitle){
    if(taskIndex >= taskList.size()){
        return;
    }

    if(newTitle.trimmed().isEmpty()) {
        return;
    }

    Task &task = taskList[taskIndex];
    task.title = newTitle.trimmed();
    taskStorage.saveTasks(taskList);
 }

void TaskManager::deleteTask(size_t taskIndex){
    if(taskIndex >= taskList.size()){
        return;
    }

    taskList.erase(taskList.begin() + taskIndex);
    taskStorage.saveTasks(taskList);
}
