##OS Concepts Simulator
#Project Overview

OS Concepts Simulator is a C++ based project designed to demonstrate core Operating System concepts through practical simulations.
Instead of only theory, this project shows how OS mechanisms work using real code examples.

The simulator covers process management, inter-process communication, multithreading, synchronization, deadlock handling, and performance comparison.

This project was created for academic learning and demonstration purposes.

#Objectives

Understand core OS concepts using practical simulations

Demonstrate process creation and communication

Explain thread synchronization issues and solutions

Show deadlock avoidance using Banker's Algorithm

Compare single-threaded vs multi-threaded performance

Highlight the importance of synchronization in shared resources

#Technologies Used

Language: C++

Platform: Linux

Compiler: GCC

Libraries Used:

thread

mutex

condition_variable

chrono

unistd.h

sys/wait.h

queue

algorithm

random

#System Modules
1. IPC: Parent <-> Child Pipe Demo

This module demonstrates inter-process communication using pipes.

A parent process creates a child using fork()

A pipe is used to send data between parent and child

Shows how processes communicate without shared memory

#Concepts covered:

fork()

pipe()

read() and write()

Process synchronization

##2. Multithreading: Race Condition and Mutex Demo

This module explains race conditions in multithreaded programs.

Multiple threads access a shared variable

First, execution without mutex shows incorrect results

Then, mutex is applied to fix the issue

Concepts covered:

Threads

Race condition

Mutex locking and unlocking

Critical section

##3. Deadlock Safety Check (Banker's Algorithm)

This module simulates deadlock avoidance using Banker's Algorithm.

Uses predefined resource allocation data

Checks whether the system is in a safe or unsafe state

Demonstrates how OS prevents deadlocks

#Concepts covered:

Deadlock

Safe state

Resource allocation

Banker's Algorithm

##4. Benchmark: Single vs Multi-Threaded Encryption

This module compares execution time of encryption tasks.

Same task is executed using:

Single thread

Multiple threads

Execution time is measured using chrono library

Concepts covered:

Performance benchmarking

Parallel execution

Time measurement

Thread efficiency

##5. Producer Consumer Problem (With Synchronization)

This module implements the Producer Consumer problem safely.

Uses mutex and condition variables

Prevents buffer overflow and underflow

Ensures proper coordination between producer and consumer

#Concepts covered:

Producer Consumer problem

Mutex

Condition variables

Thread synchronization

##6. Producer Consumer Problem (Without Synchronization)

This module demonstrates an unsafe version.

No mutex or condition variables used

Leads to inconsistent output and data corruption

Helps understand why synchronization is necessary

Concepts covered:

Race conditions

Data inconsistency

Synchronization issues

##Project Structure
OS-Concepts-Simulator/
│
├── ipc_pipe.cpp
├── race_condition.cpp
├── mutex_demo.cpp
├── bankers_algorithm.cpp
├── encryption_benchmark.cpp
├── producer_consumer_safe.cpp
├── producer_consumer_unsafe.cpp
├── README.md

How to Run

Compile any module using GCC:

g++ filename.cpp -o output -pthread


Run the executable:

./output


Note: -pthread is required for multithreading programs.

Learning Outcomes

After completing this project, you will understand:

How processes communicate in Linux

Why race conditions occur

How mutexes and condition variables work

How deadlocks are avoided

Why synchronization is critical

Performance difference between single and multi-threaded programs

Limitations

Console-based simulator

Uses fixed sample data for some modules

No GUI or visualization

Future Improvements

Add GUI for better visualization

Add scheduling algorithms simulation

Add memory management techniques

Add logging and report generation

Author

Rao Umair Ahmed
BS Computer Science
Air University
