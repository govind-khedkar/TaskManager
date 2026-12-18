#include "taskstorage.h"

#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QDebug>

QString TaskStorage::tasksFilePath() const {
    QString dataDirectory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    if(!QDir().mkpath(dataDirectory)) {
        qWarning() << "Could not create application data directory:" << dataDirectory;
        return QString();
    }

    return QDir(dataDirectory).filePath("tasks.json");
}

void TaskStorage::saveTasks(const std::vector<Task>& taskList){
    QJsonArray tasksArray;

    for(const Task &task: taskList) {
        QJsonObject taskObject;
        taskObject["title"] = task.title;
        taskObject["completed"] = task.completed;
        tasksArray.append(taskObject);
    }

    QJsonObject rootObject;
    rootObject["tasks"] = tasksArray;

    QJsonDocument document(rootObject);
    QByteArray jsonData = document.toJson(QJsonDocument::Indented);

    QString filePath = tasksFilePath();
    if(filePath.isEmpty()) {
        qWarning() << "Could not save tasks: Unable to get file path";
        return;
    }

    QSaveFile file(filePath);

    if(!file.open(QIODevice::WriteOnly)){
        qWarning() << "Could not open task file: " << file.errorString();
        return;
    }

    if(file.write(jsonData) != jsonData.size()) {
        qWarning() << "Could not write task file completely : " << file.errorString();
        file.cancelWriting();
        return;
    }

    if(!file.commit()){
        qWarning() << "Could not commit task file:" << file.errorString();
        return;
    }
}

void TaskStorage:: loadTasks(std::vector<Task> &taskList){
    QString filePath = tasksFilePath();
    if(filePath.isEmpty()) {
        qWarning() << "Could not load tasks: Unable to get file path";
        return;
    }

    QFile file(filePath);

    if(!file.exists()){
        return;
    }

    if(!file.open(QIODevice::ReadOnly)){
        qWarning() << "Could not open tasks file:" << file.errorString();
        return;
    }

    QByteArray jsonData = file.readAll();

    file.close();

    QJsonParseError parseError;


    QJsonDocument document = QJsonDocument::fromJson(jsonData, &parseError);

    if(parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parsing failed: " << parseError.errorString();
        return;
    }

    if(!document.isObject()){
        qWarning() << "Invalid JSON structure: Expected an object";
        return;
    }

    QJsonObject rootObject = document.object();

    if(!rootObject["tasks"].isArray()){
        qWarning() << "Invalid JSON structure: Expected 'tasks' array";
        return;
    }

    QJsonArray taskArray = rootObject["tasks"].toArray();

    taskList.clear();

    for(const QJsonValue &value: taskArray) {
        if(!value.isObject()) {
            qWarning() << "Invalid task entry in JSON file";
            continue;
        }
        QJsonObject taskObject = value.toObject();

        Task task;

        if(!taskObject["title"].isString() || !taskObject["completed"].isBool()) {
            qWarning() << "Invalid task entry in JSON file";
            continue;
        }


        QString taskTitle = taskObject["title"].toString().trimmed();
        if(taskTitle.isEmpty()) {
            qWarning() << "Invalid task entry in JSON file";
            continue;
        }

        task.title = taskTitle;
        task.completed = taskObject["completed"].toBool();

        taskList.push_back(task);
    }

}


