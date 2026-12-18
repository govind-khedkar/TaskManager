#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QInputDialog>
#include <QFont>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    taskManager.loadTasks();
    searchTask();
    connect(ui->pushButtonAddTask,
            &QPushButton::clicked,
            this,
            &MainWindow::addTask);

    connect(ui->lineEditSearch,
            &QLineEdit::textChanged,
            this,
            &MainWindow::searchTask);

    connect(ui->pushButtonComplete,
            &QPushButton::clicked,
            this,
            &MainWindow::makeTaskComplete);

    connect(ui->pushButtonEdit,
            &QPushButton::clicked,
            this,
            &MainWindow::editTask);

    connect(ui->pushButtonDelete,
            &QPushButton::clicked,
            this,
            &MainWindow::deleteTask);

    connect(ui->comboBoxStatus,
            &QComboBox::currentIndexChanged,
            this,
            &MainWindow::searchTask);

    connect(ui->lineEditTaskInput,
            &QLineEdit::returnPressed,
            this,
            &MainWindow::addTask);

    connect(ui->listWidgetTasks,
            &QListWidget::itemSelectionChanged,
            this,
            &MainWindow::updateActionButtons);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addTask(){
    QString taskTitle = ui->lineEditTaskInput->text().trimmed();

    if(!taskTitle.isEmpty()){
        taskManager.addTask(taskTitle);
        searchTask();
        ui->lineEditTaskInput->clear();
    }
}

void MainWindow::makeTaskComplete() {
    QListWidgetItem *selectedItem = ui->listWidgetTasks->currentItem();
    if(selectedItem == nullptr) {
        return;
    }
    size_t taskIndex = selectedItem->data(Qt::UserRole).value<size_t>();
    taskManager.makeTaskComplete(taskIndex);
    searchTask();
}


void MainWindow::editTask(){
    QListWidgetItem *selectedItem = ui->listWidgetTasks->currentItem();
    if(selectedItem == nullptr) {
        return;
    }
    size_t taskIndex = selectedItem->data(Qt::UserRole).value<size_t>();

    const auto& taskList = taskManager.getTasks();

    if(taskIndex >= taskList.size()){
        return;
    }

    const Task &task = taskList[taskIndex];
    bool ok = false;

    QString newTitle = QInputDialog::getText(
                this,
                "Edit Task",
                "Enter new task title:",
                QLineEdit::Normal,
                task.title,
                &ok);

    if (!ok || newTitle.trimmed().isEmpty()) {
            return;
    }

    taskManager.editTask(taskIndex, newTitle);
    searchTask();
 }

void MainWindow::deleteTask(){
    QListWidgetItem *selectedItem = ui->listWidgetTasks->currentItem();
    if(selectedItem == nullptr) {
        return;
    }
    size_t taskIndex = selectedItem->data(Qt::UserRole).value<size_t>();
    taskManager.deleteTask(taskIndex);
    searchTask();

}

void MainWindow::searchTask(){
    const std::vector<Task>& taskList = taskManager.getTasks();
    QString searchTitle = ui->lineEditSearch->text().trimmed();
    QString currentStatus = ui->comboBoxStatus->currentText();
    ui->listWidgetTasks->clear();

    for(size_t i = 0; i < taskList.size(); i++){
        const Task &task = taskList[i];

        if(!task.title.contains(searchTitle, Qt::CaseInsensitive))
            continue;

        if(currentStatus == "Pending" && task.completed)
            continue;

        if(currentStatus == "Completed" && !task.completed)
            continue;

        QString displayText = task.title;
        QListWidgetItem *item = new QListWidgetItem(displayText);

        if(task.completed){
            QFont font = item->font();
            font.setStrikeOut(true);
            item->setFont(font);
        }
        item->setData(Qt::UserRole, QVariant(i));
        ui->listWidgetTasks->addItem(item);

    }
    updateActionButtons();

    if(ui->listWidgetTasks->count() == 0) {
        ui->labelNoTasksFound->show();
    }
    else{
        ui->labelNoTasksFound->hide();
    }
}


void MainWindow::updateActionButtons()
{
    QListWidgetItem *selectedItem = ui->listWidgetTasks->currentItem();
    bool hasSelection = selectedItem != nullptr;

    ui->pushButtonComplete->setEnabled(hasSelection);
    ui->pushButtonEdit->setEnabled(hasSelection);
    ui->pushButtonDelete->setEnabled(hasSelection);

    if(hasSelection) {
        size_t taskIndex = selectedItem->data(Qt::UserRole).value<size_t>();

        const auto& taskList = taskManager.getTasks();

        if(taskIndex < taskList.size() && taskList[taskIndex].completed) {
            ui->pushButtonComplete->setText("Mark Pending");
        }
        else {
            ui->pushButtonComplete->setText("Complete");
        }
    }
    else {
        ui->pushButtonComplete->setText("Complete");
    }
}
