// C++ Pointer Project
// Ian Vang
// CISC 192
// 12/12/25

#include <iostream>
#include <limits>
#include <string>

#include "Task.h"
#include "PartA.h"
#include "RawTaskArray.h"
#include "TaskManager.h"

// This keeps the menu loops concise while avoiding multiple repeat error codes
static void clearInputLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt) {
    int x = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            clearInputLine();
            return x;
        }
        std::cin.clear();
        clearInputLine();
        std::cout << "Invalid number. Please enter a valid number.\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

// Part A of the project. Task (1) and (2) are stack-allocated. This allows for automatic clean up and does not require (new) or (delete) as it is done when the function is closed.
static void runPartA() {
    std::cout << "\nPart A- Raw Pointers to Stack Objects\n";

    // Stack-allocated objects (no new/delete)
    Task t1(1, "Status before operation");
    Task t2(2, "Status before operation");

    // Raw pointers to stack objects
    Task* p1 = &t1;
    Task* p2 = &t2;

    std::cout << "Before:\n";
    std::cout << "Task " << p1->getId() << " - " << p1->getDescription()
              << " | completed? " << (p1->isCompleted() ? "yes" : "no") << "\n";
    std::cout << "Task " << p2->getId() << " - " << p2->getDescription()
              << " | completed? " << (p2->isCompleted() ? "yes" : "no") << "\n";

    // Helper function to modify stack-allocated object
    completeTask(p1);

    // follows the pointer to the object it points to and applies markCompleted() method on said object
    (*p2).markCompleted();

    std::cout << "After:\n";
    std::cout << "Task " << p1->getId() << " - " << p1->getDescription()
              << " | completed? " << (p1->isCompleted() ? "yes" : "no") << "\n";
    std::cout << "Task " << p2->getId() << " - " << p2->getDescription()
              << " | completed? " << (p2->isCompleted() ? "yes" : "no") << "\n";
}

// Part B of the project. Dynamic memory using (new/delete).
// creates an array of Tasks on the heap using new. Because of this, we must also call delete at the end because it does not automatically get cleaned up like in part A.
static void runPartB() {
    std::cout << "\n=== Part B: Dynamic array using new[] / delete[] ===\n";

    int capacity = 5;
    int size = 0;
// Heap allocation, capacity is the number of Task objects that can be stored in the said array. Size is the current amount of tasks.
    Task* tasks = new Task[capacity];

    bool done = false;
    while (!done) {
        std::cout << "\n[Part B Menu]\n"
                  << "1) Add task\n"
                  << "2) Mark completed by id\n"
                  << "3) Remove task by id\n"
                  << "4) List tasks\n"
                  << "5) Exit Part B\n";

        int choice = readInt("Choose: ");

        switch (choice) {
        case 1: {
            std::string desc = readLine("Description: ");
            addTask(tasks, size, capacity, desc);
            break;
        }
        case 2: {
            int id = readInt("ID to complete: ");
            completeTaskById(tasks, size, id);
            break;
        }
        case 3: {
            int id = readInt("ID to remove: ");
            removeTask(tasks, size, id);
            break;
        }
        case 4:
            listTasks(tasks, size);
            break;
        case 5:
            done = true;
            break;
        default:
            std::cout << "Invalid option.\n";
            break;
        }
    }

    delete[] tasks;
    tasks = nullptr;

    std::cout << "Exited Part B.\n";
}

// Part C of the project. Smart Pointer Version (std::unique_ptr)
// TaskManager has its own task array using std::unique_ptr[] This allows memory to be cleaned when TaskManager is finished.
// As it is only called inside of part C, if part C were to be finished, it would automatically clean up memory. Therefore a manual delete is not needed.
static void runPartC() {
    std::cout << "\nPart C: TaskManager using std::unique_ptr<Task[]>\n";

    TaskManager tm(5);

    bool done = false;
    while (!done) {
        std::cout << "\n[Part C Menu]\n"
                  << "1) Add task\n"
                  << "2) Mark completed by id\n"
                  << "3) Remove task by id\n"
                  << "4) List tasks\n"
                  << "5) Exit Part C\n";

        int choice = readInt("Choose: ");

        switch (choice) {
        case 1: {
            std::string desc = readLine("Description: ");
            tm.addTask(desc);
            break;
        }
        case 2: {
            int id = readInt("ID to complete: ");
            tm.completeTask(id);
            break;
        }
        case 3: {
            int id = readInt("ID to remove: ");
            tm.removeTask(id);
            break;
        }
        case 4:
            tm.listTasks();
            break;
        case 5:
            done = true;
            break;
        default:
            std::cout << "Invalid option.\n";
            break;
        }
    }

    std::cout << "Exited Part C. No manual delete needed.\n";
}

// Runs part A, then gives the user a menu interface to select options from. This allows part B and C to be run.
int main() {
    runPartA();

    bool done = false;
    while (!done) {
        std::cout << "\nMenu\n"
                  << "1) Run Part B\n"
                  << "2) Run Part C\n"
                  << "3) Quit\n";

        int choice = readInt("Choose: ");
        switch (choice) {
        case 1:
            runPartB();
            break;
        case 2:
            runPartC();
            break;
        case 3:
            done = true;
            break;
        default:
            std::cout << "Invalid option.\n";
            break;
        }
    }

    std::cout << "bye-bye.\n";
    return 0;
}