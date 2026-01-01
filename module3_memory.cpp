#include "module3_memory.h"
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Structure to represent a memory block
struct MemoryBlock {
    int id;
    int size;
    int processId; // -1 if free
};

// Initialize memory with default values
void initializeMemory(vector<MemoryBlock>& memory) {
    memory = {
        {1, 100, -1},
        {2, 500, -1},
        {3, 200, -1},
        {4, 300, -1},
        {5, 600, -1}
    };
    cout << "Memory Initialized with 5 blocks.\n";
}

// Display Memory State
void displayMemory(const vector<MemoryBlock>& memory) {

    cout << "\n--- Current Memory State ---\n";

    cout << left << setw(10) << "Block ID" << setw(10) << "Size" << setw(15) << "Status" << endl;
    for (const auto& block : memory) {

        cout << left << setw(10) << block.id << setw(10) << block.size;

        if (block.processId != -1)
            cout << "Allocated (P" << block.processId << ")";
        else
            cout << "Free";
        cout << endl;
    }
}

// First Fit Algorithm
void firstFit(vector<MemoryBlock>& memory, int pId, int pSize) {
    bool allocated = false;

    for (auto& block : memory) {
        if (block.processId == -1 && block.size >= pSize) {
            block.processId = pId;
            allocated = true;
            cout << "Process " << pId << " allocated to Block " << block.id << " (First Fit).\n";
            break;
        }
    }
    if (!allocated) cout << "Process " << pId << " could not be allocated.\n";
}

// Best Fit Algorithm
void bestFit(vector<MemoryBlock>& memory, int pId, int pSize) {

    int bestIdx = -1;
    for (int i = 0; i < memory.size(); i++) {

        if (memory[i].processId == -1 && memory[i].size >= pSize) {

            if (bestIdx == -1 || memory[i].size < memory[bestIdx].size) {
                bestIdx = i;
            }
        }
    }

    if (bestIdx != -1) 
    {
        memory[bestIdx].processId = pId;
        cout << "Process " << pId << " allocated to Block " << memory[bestIdx].id << " (Best Fit).\n";
    }
    else
    {
        cout << "Process " << pId << " could not be allocated.\n";
    }
}

// Worst Fit Algorithm
void worstFit(vector<MemoryBlock>& memory, int pId, int pSize)
{
    int worstIdx = -1;
    for (int i = 0; i < memory.size(); i++)
    {
        if (memory[i].processId == -1 && memory[i].size >= pSize)
        {
            if (worstIdx == -1 || memory[i].size > memory[worstIdx].size)
             {
                worstIdx = i;
            }
        }
    }

    if (worstIdx != -1)
    {
        memory[worstIdx].processId = pId;
        cout << "Process " << pId << " allocated to Block " << memory[worstIdx].id << " (Worst Fit).\n";
    }
    else
    {
        cout << "Process " << pId << " could not be allocated.\n";
    }
}

void runModule3() {
    vector<MemoryBlock> memory;
    initializeMemory(memory);

    int choice;
    do {
        cout << "\n===== MODULE 3: MEMORY ALLOCATION =====\n";
        cout << "1. Display Memory\n";
        cout << "2. Allocate Process (First Fit)\n";
        cout << "3. Allocate Process (Best Fit)\n";
        cout << "4. Allocate Process (Worst Fit)\n";
        cout << "5. Reset Memory\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice >= 2 && choice <= 4) {
            int pid, size;
            cout << "Enter Process ID: "; cin >> pid;
            cout << "Enter Process Size: "; cin >> size;
            if (choice == 2) firstFit(memory, pid, size);
            else if (choice == 3) bestFit(memory, pid, size);
            else if (choice == 4) worstFit(memory, pid, size);
        }
        else if (choice == 1) displayMemory(memory);
        else if (choice == 5) initializeMemory(memory);

    } while (choice != 0);
}