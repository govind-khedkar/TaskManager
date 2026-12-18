#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "taskmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    TaskManager taskManager;
    void addTask();
    void makeTaskComplete();
    void editTask();
    void deleteTask();
    void searchTask();
    void updateActionButtons();

};
#endif // MAINWINDOW_H


