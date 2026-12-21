# TaskManager

A desktop task management application built using C++17 and Qt 6 Widgets.

TaskManager allows users to create, manage, search, filter and organize tasks. Task data is stored locally in JSON format, allowing tasks to remain available after restarting the application.

## Download

A ready-to-run Windows version is available through GitHub Releases.

**[Download TaskManager v1.0.0 for Windows](https://github.com/govind-khedkar/TaskManager/releases/tag/v1.0.0)**

### How to Run

1. Download the Windows ZIP file from the release assets.
2. Extract the ZIP file.
3. Run `TaskManager.exe`.

No Qt installation or development environment is required.

## Features

- **Add Tasks:** Create new tasks.
- **Complete Tasks:** Mark tasks as completed or pending.
- **Edit Tasks:** Modify existing task titles.
- **Delete Tasks:** Remove tasks.
- **Search Tasks:** Search tasks by title.
- **Filter Tasks:** Filter tasks by All, Pending or Completed status.
- **Data Persistence:** Automatically save and load tasks using local JSON storage.
- **Input Validation:** Prevent empty task entries.
- **Error Handling:** Handle invalid JSON data and file operation failures.

## Screenshots

### Main Dashboard

![Main Dashboard](Screenshots/01-main-dashboard.png)

### Search Functionality

![Search Functionality](Screenshots/02-search-functionality.png)

### Status Filtering

![Status Filtering](Screenshots/03-status-filtering.png)

## Technologies Used

- **Language:** C++17
- **Framework:** Qt 6 Widgets
- **IDE:** Qt Creator
- **Build System:** CMake
- **Compiler:** MinGW 13.1.0 (64-bit)
- **Data Storage:** JSON
- **Version Control:** Git

## Project Structure

```text
TaskManager/
│
├── Screenshots/
│
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── mainwindow.ui
│
├── task.h
│
├── taskmanager.h
├── taskmanager.cpp
│
├── taskstorage.h
├── taskstorage.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Architecture

The application follows a simple separation of responsibilities.

| Component | Responsibility |
|---|---|
| MainWindow | Handles the graphical interface and user interactions. |
| TaskManager | Handles task operations and application logic. |
| Task | Represents individual task data. |
| TaskStorage | Handles JSON serialization and file persistence. |

The application follows this interaction flow:

```text
MainWindow
    |
    v
TaskManager
    |
    v
TaskStorage
    |
    v
Local JSON File
```

## Prerequisites

To build the application from source, you need:

- Windows 10 or later.
- Qt 6 with the Widgets module.
- CMake.
- MinGW 64-bit compiler.
- Qt Creator (optional).

The project was developed and tested using Qt 6.10.3 and MinGW 13.1.0 (64-bit).

## Build and Run

### Using Qt Creator

1. Clone or download the repository.
2. Open Qt Creator.
3. Select **File → Open File or Project**.
4. Navigate to the project directory and select `CMakeLists.txt`.
5. Select a configured Qt 6 MinGW kit.
6. Configure the CMake project.
7. Build the project.
8. Run the TaskManager application.

### Using CMake

Open a terminal configured with the Qt and MinGW toolchain.

Clone the repository:

```bash
git clone https://github.com/govind-khedkar/TaskManager.git
cd TaskManager
```

Configure the project:

```bash
cmake -S . -B build -G "MinGW Makefiles"
```

Build the application:

```bash
cmake --build build
```

The generated executable is named `TaskManager.exe`.

## Data Storage

Task data is stored locally in JSON format.

The application uses Qt's `QStandardPaths::AppDataLocation` to determine the application-specific data directory.

Tasks are automatically saved when modifications are made and loaded when the application starts.

## Project Purpose

This project was developed for learning and portfolio purposes, with a focus on:

- Practical C++ application development.
- Object-oriented programming.
- Qt Widgets and event-driven programming.
- Separation of responsibilities.
- Data persistence and error handling.
- Application building and deployment.
