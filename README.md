# OS Concepts Simulator

A C++ based simulation suite designed to bridge the gap between Operating System theory and practical implementation. This project demonstrates core OS mechanisms—ranging from process management to synchronization—through executable code.

## 📌 Project Objectives

* **Practical Learning:** Understand core OS concepts via hands-on simulations.
* **Process Management:** Demonstrate process creation and Inter-Process Communication (IPC).
* **Concurrency Control:** Explain thread synchronization issues and their solutions.
* **Deadlock Prevention:** Show deadlock avoidance using the Banker's Algorithm.
* **Benchmarking:** Compare execution efficiency between single-threaded and multi-threaded environments.

---

## 🛠 Technologies & Libraries

* **Language:** C++
* **Environment:** Linux (Ubuntu/Debian recommended)
* **Compiler:** GCC/G++
* **C++ Standard Libraries:** * `<thread>`, `<mutex>`, `<condition_variable>` (Concurrency)
* `<chrono>` (Timing/Benchmarking)
* `<queue>`, `<algorithm>`, `<random>` (Data Logic)


* **Linux Headers:**
* `<unistd.h>` (System calls)
* `<sys/wait.h>` (Process management)



---

## 🧩 System Modules

### 1. IPC: Parent ↔ Child Pipe Demo

Demonstrates how independent processes exchange data without shared memory using a unidirectional pipe.

* **Logic:** A parent process creates a child via `fork()`. A pipe is established for data transfer.
* **Key Concepts:** `fork()`, `pipe()`, `read()`, `write()`, and Process Synchronization.

### 2. Multithreading: Race Condition & Mutex Demo

Visualizes the chaos of unsynchronized shared resources and the "fix" provided by Mutex.

* **Scenario:** Multiple threads incrementing a shared variable simultaneously.
* **Key Concepts:** Race conditions, Critical Sections, and Mutex Locking/Unlocking.

### 3. Deadlock Safety (Banker's Algorithm)

A simulation of resource allocation to ensure the system remains in a "Safe State."

* **Logic:** Uses resource allocation and request matrices to predict if a process request will lead to a deadlock.
* **Key Concepts:** Deadlock Avoidance, Safe Sequence, Resource Allocation.

### 4. Benchmark: Encryption Performance

A comparison module to measure the speedup gained from parallel execution.

* **Scenario:** Encrypting a large data block using single vs. multiple threads.
* **Key Concepts:** Performance Benchmarking, Parallelism, Thread Efficiency.

### 5. Producer-Consumer Problem

Demonstrates safe data exchange between threads using a bounded buffer.

* **Safe Version:** Uses `mutex` and `condition_variable` to prevent overflow/underflow.
* **Unsafe Version:** Shows what happens (data corruption/crashes) without synchronization.

---

## 📂 Project Structure

```text
OS-Concepts-Simulator/
│
├── ipc_pipe.cpp               # Parent-Child communication
├── race_condition.cpp         # Race condition demonstration
├── mutex_demo.cpp             # Fixing race conditions with Mutex
├── bankers_algorithm.cpp      # Deadlock avoidance logic
├── encryption_benchmark.cpp   # Single vs Multi-threaded performance
├── producer_consumer_safe.cpp # Synced Producer-Consumer
├── producer_consumer_unsafe.cpp # Unsynced Producer-Consumer
└── README.md                  # Project documentation

```

---

## 🚀 How to Run

1. **Clone the repository:**
```bash
git clone https://github.com/YourUsername/OS-Concepts-Simulator.git
cd OS-Concepts-Simulator

```


2. **Compile a module:**
To compile a multithreaded module (e.g., the Mutex demo):
```bash
g++ mutex_demo.cpp -o mutex_demo -pthread

```


3. **Run the executable:**
```bash
./mutex_demo

```


> **Note:** The `-pthread` flag is mandatory for any module utilizing C++ threads.


## 📈 Learning Outcomes

* Deep understanding of **Linux System Calls**.
* Mastery of **Thread Synchronization** primitives.
* Ability to identify and mitigate **Race Conditions** and **Deadlocks**.
* Insight into the performance benefits of **Parallelism**.

## 🚧 Limitations & Future Scope

* **Current:** Console-based output with fixed sample data.
* **Future:** * Add a GUI/TUI for real-time visualization of threads.
* Implement CPU Scheduling algorithms (FCFS, Round Robin).
* Simulate Memory Management (Paging, LRU Cache).
## 👤 Author

**Rao Umair Ahmed** BS Computer Science, Air University
