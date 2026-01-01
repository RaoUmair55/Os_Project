#include "module1_scheduling.h"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Print Gantt chart
void printGanttChart(vector<int> &timeline) {
    cout << "\nGantt Chart:\n";
    cout << "|";
    for (int i = 0; i < timeline.size(); i++) {
        cout << " P" << timeline[i] << " |";
    }
    cout << "\n";
}

// FCFS Scheduling
void fcfs(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.arrival < b.arrival; });

    int currentTime = 0;
    vector<int> order;

    cout << "\n--- FCFS Scheduling Results ---\n";
    cout << "PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";

    for (int i = 0; i < p.size(); i++) {
        if (currentTime < p[i].arrival)
            currentTime = p[i].arrival;
        
        // Gantt chart logic: add process ID to timeline
        order.push_back(p[i].pid);
        
        currentTime += p[i].burst;
        p[i].completion = currentTime;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;

        cout << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].completion << "\t\t" << p[i].turnaround << "\t\t" << p[i].waiting << "\n";
    }

    printGanttChart(order);
}

// SJF Non-preemptive (ignoring arrival for simplicity as per original code, or sorting by burst)
void sjf(vector<Process> p) {
    // which sorts purely by burst for simplicity in this demo.
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.burst < b.burst; });

    int currentTime = 0;
    vector<int> order;

    cout << "\n--- SJF Scheduling Results ---\n";
    cout << "PID\tBurst\tCompletion\tTurnaround\tWaiting\n";

    for (int i = 0; i < p.size(); i++) {
        currentTime += p[i].burst;
        p[i].completion = currentTime;
        p[i].turnaround = p[i].completion; // arrival assumed 0 based on logic
        p[i].waiting = p[i].turnaround - p[i].burst;

        cout << p[i].pid << "\t" << p[i].burst << "\t" << p[i].completion
             << "\t\t" << p[i].turnaround << "\t\t" << p[i].waiting << "\n";

        order.push_back(p[i].pid);
    }

    printGanttChart(order);
}

// SRTF (Preemptive SJF)
void srtf(vector<Process> p) {
    int n = p.size();
    vector<int> timeline;
    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
        remaining[i] = p[i].burst;

    int completed = 0, currentTime = 0;
    int minIndex;
    
  

    while (completed < n) {
        minIndex = -1;
        int minBurst = 1e9;
        
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && remaining[i] > 0 && remaining[i] < minBurst) {
                minBurst = remaining[i];
                minIndex = i;
            }
        }

        if (minIndex == -1) {
            currentTime++;
            continue;
        }

        // Execute one time unit
        remaining[minIndex]--;
        timeline.push_back(p[minIndex].pid);
        currentTime++;

        if (remaining[minIndex] == 0) {
            completed++;
            p[minIndex].completion = currentTime;
            p[minIndex].turnaround = p[minIndex].completion - p[minIndex].arrival;
            p[minIndex].waiting = p[minIndex].turnaround - p[minIndex].burst;
        }
    }

    cout << "\n--- SRTF Scheduling Results ---\n";
    cout << "PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].completion << "\t\t" << p[i].turnaround << "\t\t" << p[i].waiting << "\n";
    }

    printGanttChart(timeline);
}

// Round Robin Scheduling
void roundRobin(vector<Process> p, int quantum) {
    int n = p.size();
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.arrival < b.arrival; });

    vector<int> rem(n);
    for (int i = 0; i < n; i++) rem[i] = p[i].burst;

    vector<int> ready;
    vector<int> gantt;
    int currentTime = 0, completed = 0;

   
    
    ready.push_back(0); // Assuming sorted index 0 arrives first at 0 or is the first to check



    vector<bool> inQueue(n, false);
    inQueue[0] = true;

    // Resetting current time to first process arrival if needed, but let's stick to 0
    if(p[0].arrival > 0) currentTime = p[0].arrival;

    while (completed < n) {
        if (ready.empty()) {
            // Check if any process can be added
            bool added = false;
            for(int i=0; i<n; i++) {
                if(rem[i] > 0 && !inQueue[i]) {
                    ready.push_back(i);
                    inQueue[i] = true;
                    if(p[i].arrival > currentTime) currentTime = p[i].arrival;
                    added = true;
                    break;
                }
            }
            if(!added) {
                currentTime++;
                continue; 
            }
        }

        int idx = ready.front();
        ready.erase(ready.begin());

        int run = min(quantum, rem[idx]);

        for (int i = 0; i < run; i++) {
            gantt.push_back(p[idx].pid);
            currentTime++;
            rem[idx]--;
        }
        
        // Add new arrivals
        for (int i = 0; i < n; i++) {
            if (rem[i] > 0 && p[i].arrival <= currentTime && !inQueue[i]) {
                ready.push_back(i);
                inQueue[i] = true;
            }
        }
        
        if (rem[idx] > 0) {
            ready.push_back(idx);
        } else {
            completed++;
            p[idx].completion = currentTime;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
        }
    }

    cout << "\n--- Round Robin (Q = " << quantum << ") ---\n";
    cout << "PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].completion << "\t\t" << p[i].turnaround << "\t\t" << p[i].waiting << "\n";
    }

    printGanttChart(gantt);
}

void runModule1() {
    int n;
    cout << "\n=== MODULE 1: CPU SCHEDULING ===\n";
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    for (int i = 0; i < n; i++) {
        cout << "Process " << i + 1 << ":\n";
        cout << "  Arrival time: ";
        cin >> processes[i].arrival;
        cout << "  Burst time: ";
        cin >> processes[i].burst;
        processes[i].pid = i + 1;
    }

    int choice;
    do {
        cout << "\n[ Scheduling Menu ]\n";
        cout << "1. FCFS\n2. SJF\n3. SRTF (Preemptive SJF)\n4. Round Robin\n5. Back to Main Menu\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1: fcfs(processes); break;
        case 2: sjf(processes); break;
        case 3: srtf(processes); break;
        case 4: {
            int q;
            cout << "Enter time quantum: ";
            cin >> q;
            roundRobin(processes, q);
            break;
        }
        case 5: cout << "Returning to Main Menu...\n"; break;
        default: cout << "Invalid choice!\n"; break;
        }
    } while (choice != 5);
}