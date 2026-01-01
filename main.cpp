#include <iostream>
#include "module1_scheduling.h"
#include "module2_process_ipc.h"
#include "module3_memory.h"

using namespace std;

void displayMainMenu() {
    cout << "\n========================================\n";
    cout << "   OS CONCEPTS SIMULATOR SUITE\n";
    cout << "========================================\n";
    cout << "1. Module 1: CPU Scheduling Simulator\n";
    cout << "2. Module 2: Process Management & IPC\n";
    cout << "3. Module 3: Memory Allocation Simulator\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        displayMainMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        switch (choice) {
            case 1:
                runModule1();
                break;
            case 2:
                runModule2();
                break;
            case 3:
                runModule3();
                break;
            case 0:
                cout << "Exiting Simulator. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}