#ifndef MODULE1_SCHEDULING_H
#define MODULE1_SCHEDULING_H

#include <vector>

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining; // for SRTF
    int completion;
    int waiting;
    int turnaround;
};

// Main function to run this module's menu
void runModule1();

#endif