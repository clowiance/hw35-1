#include <iostream>
#include <vector>
#include <fstream>
#include <random>
#include <stack>
#include <string>
#include <algorithm>

using namespace std;

enum Priority {
    low,
    medium,
    high
};

struct Deadline {
    int day;
    int month;
    int year;

    void display() const {
        cout << day << "/" << month << "/" << year;
    }

    bool operator<(const Deadline& other) const {
        if (year != other.year) {
            return year < other.year;
        }
        if (month != other.month) {
            return month < other.month;
        }
        return day < other.day;
    }
};

struct Task {
private:
    int id;
    string name;
    string status;
    Priority priority;
    Deadline deadline;

    int generate_id() {
        static random_device randomDevice;
        static mt19937 generator(randomDevice());
        uniform_int_distribution<int> distribution(1, 9999);
        return distribution(generator);
    }
public:
    Task(const string& taskName, Priority taskPriority, Deadline taskDeadline, const string& taskStatus = "not started") {
        this->id = generate_id();
        this->name = taskName;
        this->status = taskStatus;
        this->priority = taskPriority;
        this->deadline = taskDeadline;
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getStatus() const {
        return status;
    }

    Priority getPriority() const {
        return priority;
    }

    Deadline getDeadline() const {
        return deadline;
    }

    void setStatus(const string& newStatus) {
        status = newStatus;
    }
};

class Logger {
public:
    static void logAction(const string& actionDescription) {
        ofstream logFile("actions.log", ios::app);
        if (logFile.is_open()) {
            logFile << "дiя: " << actionDescription << endl;
            logFile.close();
        }
    }
};

struct SortByDeadline {
    bool operator()(const Task& first, const Task& second) const {
        return first.getDeadline() < second.getDeadline();
    }
};

struct SortByPriority {
    bool operator()(const Task& first, const Task& second) const {
        return first.getPriority() > second.getPriority();
    }
};

struct SortByStatus {
    bool operator()(const Task& first, const Task& second) const {
        return first.getStatus() < second.getStatus();
    }
};

struct SortCombined {
    bool operator()(const Task& first, const Task& second) const {
        if (first.getPriority() != second.getPriority()) {
            return first.getPriority() > second.getPriority();
        }
        return first.getDeadline() < second.getDeadline();
    }
};

class TaskManager {
private:
    vector<Task> taskList;

public:
    void addTask(const Task& newTask) {
        taskList.push_back(newTask);
        Logger::logAction("додано таску: " + newTask.getName() + " [айдiшник: " + to_string(newTask.getId()) + "]");
    }

    void removeTaskById(int taskId) {
        auto iterator = remove_if(taskList.begin(), taskList.end(), [taskId](const Task& task) {
            return task.getId() == taskId;
            });

        if (iterator != taskList.end()) {
            Logger::logAction("видалено таску за айдiшником: " + to_string(taskId));
            taskList.erase(iterator, taskList.end());
        }
    }

    void sortTasks(int userChoice) {
        if (userChoice == 1) {
            sort(taskList.begin(), taskList.end(), SortByPriority());
        }
        else if (userChoice == 2) {
            sort(taskList.begin(), taskList.end(), SortByDeadline());
        }
        else if (userChoice == 3) {
            sort(taskList.begin(), taskList.end(), SortByStatus());
        }
        else if (userChoice == 4) {
            sort(taskList.begin(), taskList.end(), SortCombined());
        }
        else {
            cout << "помилочка" << endl;
            return;
        }
        Logger::logAction("сортування за типом: " + to_string(userChoice));
    }

    void displayTasks() const {
        cout << "\n--- СПИСОК ТАСОК ---" << endl;
        for (const auto& task : taskList) {
            cout << "айдiшник: " << task.getId() << " | "
                << "назва: " << task.getName() << " | "
                << "прiоритет: " << task.getPriority() << " | "
                << "статус: " << task.getStatus() << " | "
                << "дедлайн: ";
            task.getDeadline().display();
            cout << endl;
        }
        cout << "----------------------" << endl;
    }
};

class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() {
    }
};

class AddTaskCommand : public Command {
private:
    TaskManager* manager;
    Task taskToProcess;

public:
    AddTaskCommand(TaskManager* taskMgr, Task taskObj)
        : manager(taskMgr), taskToProcess(taskObj) {
    }

    void execute() override {
        manager->addTask(taskToProcess);
    }

    void undo() override {
        manager->removeTaskById(taskToProcess.getId());
    }
};

int main() {
    setlocale(LC_ALL, "uk_UA.UTF8");

    TaskManager taskManager;
    stack<Command*> commandHistory;

    Deadline d1 = { 10, 5, 2026 };
    Deadline d2 = { 1, 3, 2026 };
    Deadline d3 = { 15, 4, 2026 };

    Task t1("дизайн", high, d1);
    Task t2("код", medium, d2);
    Task t3("тести", high, d3);

    Command* cmd1 = new AddTaskCommand(&taskManager, t1);
    cmd1->execute();
    commandHistory.push(cmd1);

    Command* cmd2 = new AddTaskCommand(&taskManager, t2);
    cmd2->execute();
    commandHistory.push(cmd2);

    Command* cmd3 = new AddTaskCommand(&taskManager, t3);
    cmd3->execute();
    commandHistory.push(cmd3);

    taskManager.displayTasks();

    cout << "виберiть якесь чотке сортування:" << endl;
    cout << "1. прiоритет" << endl;
    cout << "2. дедлайн" << endl;
    cout << "3. статус" << endl;
    cout << "4. комбiноване" << endl;

    int choice;
    cin >> choice;

    taskManager.sortTasks(choice);
    taskManager.displayTasks();

    while (!commandHistory.empty()) {
        delete commandHistory.top();
        commandHistory.pop();
    }

}
