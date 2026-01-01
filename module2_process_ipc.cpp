#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <thread>      
#include <mutex>       
#include <unistd.h>    
#include <sys/wait.h>  
#include <chrono> // For timing
#include <random> 
#include <queue>
#include <condition_variable>


using namespace std;

void printHeader(const string& title) {
    cout << "\n========================================\n";
    cout << "   " << title << "\n";
    cout << "========================================\n";
}
// MODULE 4: Benchmarking Single vs Multi-Threaded Encryption

void encryptRange(vector<char>& data, int start, int end, int key) {
    for (int i = start; i < end; ++i) {
        // Simple Caesar Cipher (adding key to value)
        data[i] = data[i] + key;
    }
}

void runEncryptionBenchmark() {
    printHeader("Benchmark: Single vs Multi-Threaded Encryption");

    int key;
    cout << "Enter encryption key (integer shift, e.g., 5): ";
    cin >> key;

    // 1. Setup Data (50 MB of dummy text)
    const int DATA_SIZE = 50 * 1024 * 1024; 
    cout << "Generating 50MB of random data... Please wait.\n";
    
    vector<char> originalData(DATA_SIZE);
    for(int i=0; i<DATA_SIZE; i++) {
        originalData[i] = 'A' + (rand() % 26); // Fill with A-Z
    }

    cout << "Data generated. Starting Benchmark...\n";

    // SINGLE THREAD
    vector<char> data1 = originalData; // Copy data
    cout << "\n1. Running Single-Threaded Encryption...";
    
    auto start1 = chrono::high_resolution_clock::now();
    encryptRange(data1, 0, DATA_SIZE, key); // Process ALL data in one go
    auto end1 = chrono::high_resolution_clock::now();
    
    auto duration1 = chrono::duration_cast<chrono::milliseconds>(end1 - start1).count();
    cout << " DONE!\n";
    cout << ">> Time taken: " << duration1 << " ms\n";

    // TEST 2: MULTI THREAD (4 Threads)
    vector<char> data2 = originalData; // Copy data fresh
    int numThreads = 4; // Or use thread::hardware_concurrency()
    vector<thread> threads;
    int chunkSize = DATA_SIZE / numThreads;

    cout << "\n2. Running Multi-Threaded Encryption (" << numThreads << " threads)...";

    auto start2 = chrono::high_resolution_clock::now();
    
    // Launch threads
    for(int i=0; i<numThreads; i++) {
        int start = i * chunkSize;
        int end = (i == numThreads - 1) ? DATA_SIZE : (i + 1) * chunkSize;
        threads.push_back(thread(encryptRange, ref(data2), start, end, key));
    }

    // Join threads (wait for them to finish)
    for(auto& t : threads) {
        t.join();
    }

    auto end2 = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::milliseconds>(end2 - start2).count();
    
    cout << " DONE!\n";
    cout << ">> Time taken: " << duration2 << " ms\n";

    //RESULTS
    cout << "\n----------------------------------------\n";
    if (duration2 < duration1) {
        cout << "Multithreading was " << (float)duration1 / duration2 << "x FASTER!\n";
    } else {
        cout << "Multithreading was slower (Overhead exceeded processing time).\n";
    }
    cout << "----------------------------------------\n";
}


// MODULE 1: IPC (Parent <-> Child using Pipe)
void runPipeIPC() {
    printHeader("IPC: Unidirectional Pipe (Parent -> Child)");
    

    int pipe_fd[2]; // pipe_fd[0] is read end, pipe_fd[1] is write end
    if (pipe(pipe_fd) == -1) {
        perror("pipe creation failed");
        return;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return;
    }

    if (pid > 0) {
        // Parent Process (Writer)
        close(pipe_fd[0]); 

        string message = "Hello from Parent! Please convert me to uppercase.";
        cout << "Parent (PID " << getpid() << "): Sending message: " << message << endl;

        // Write message to the pipe
        write(pipe_fd[1], message.c_str(), message.size() + 1);
        close(pipe_fd[1]); 

        // Wait for child to finish
        waitpid(pid, NULL, 0);
        cout << "Parent: Child finished.\n";
    } else {
        // Child Process (Reader)
        close(pipe_fd[1]);

        char buffer[256];
        ssize_t n = read(pipe_fd[0], buffer, sizeof(buffer));

        if (n > 0) {
            string received_msg(buffer);
            cout << "Child (PID " << getpid() << "): Received: " << received_msg << endl;

            // Simple processing: convert to UPPERCASE
            transform(received_msg.begin(), received_msg.end(), received_msg.begin(), ::toupper);
            cout << "Child: Processed (Uppercase): " << received_msg << endl;
        } else {
            cout << "Child: No message received or read error.\n";
        }
        close(pipe_fd[0]);
        _exit(0);
    }
}

// MODULE 2: Multithreading Demos (Race Condition & Mutex)

// Shared variables
int sharedCounter = 0;
const int INCREMENTS = 50000;
mutex counterMutex; 

// Function with Race Condition
void increment_no_mutex(int id) {
    for (int i = 0; i < INCREMENTS; ++i) {
        sharedCounter++; // Critical section: data race
    }
    cout << "Thread " << id << " finished (no-mutex).\n";
}

// Function with Mutex Protection
void increment_with_mutex(int id) {
    for (int i = 0; i < INCREMENTS; ++i) {
        // Lock the mutex before accessing the shared resource
        counterMutex.lock();
        sharedCounter++;
        // Unlock the mutex after accessing the shared resource
        counterMutex.unlock();
    }
    cout << "Thread " << id << " finished (mutex protected).\n";
}

void runMultithreadingModule() {
    printHeader("Multithreading: Race Condition vs. Mutex");

    // 1. Race Condition Demonstration
    sharedCounter = 0;
    cout << "\n--- 1. Race Condition (NO Mutex) ---\n";
    thread t1(increment_no_mutex, 1);
    thread t2(increment_no_mutex, 2);
    t1.join();
    t2.join();

    long long expected = 2LL * INCREMENTS;
    cout << "Expected Counter: " << expected << "\n";
    cout << "Observed Counter: " << sharedCounter << "\n";
    cout << "(Observed < Expected usually means a race condition occurred.)\n";

    //  2. Mutex Protected Demonstration
    sharedCounter = 0;
    cout << "\n--- 2. Mutex Protected ---\n";
    thread t3(increment_with_mutex, 3);
    thread t4(increment_with_mutex, 4);
    t3.join();
    t4.join();

    cout << "Expected Counter: " << expected << "\n";
    cout << "Observed Counter: " << sharedCounter << "\n";
    cout << "(Observed should now equal Expected, demonstrating mutual exclusion.)\n";
    
}

// MODULE 3: Deadlock Detection (Banker's Algorithm)
// Simplified Banker's Safety Check (Core Logic)
bool isSafe(int n, int m, const vector<vector<int>>& alloc,
            const vector<vector<int>>& need, vector<int> avail,
            vector<int>& safeSeq) {

    vector<bool> finish(n, false);
    safeSeq.clear(); // Clear previous sequence

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int p = 0; p < n; ++p) {
            if (!finish[p]) {
                int j;
                // Check if Process P's NEED is <= AVAILABLE
                for (j = 0; j < m; ++j) {
                    if (need[p][j] > avail[j]) break;
                }

                if (j == m) {
                    // This process can finish, release its resources
                    for (int k = 0; k < m; ++k) avail[k] += alloc[p][k];
                    safeSeq.push_back(p);
                    finish[p] = true;
                    found = true;
                    ++count;
                }
            }
        }
        if (!found) return false; // No process could finish in this iteration
    }
    return true; // All processes finished
}

void runBankersAlgorithm() {
    printHeader("Deadlock Detection: Banker's Algorithm");
    

    // Example simplified data (P=3, R=3)
    int n = 3; // Processes P0, P1, P2
    int m = 3; // Resource Types R0, R1, R2

    // Example: (R0, R1, R2)
    // P0 needs (7, 5, 3), has (0, 1, 0) -> Need (7, 4, 3)
    vector<vector<int>> alloc = { {0, 1, 0}, {2, 0, 0}, {3, 0, 2} };
    vector<vector<int>> maxv = { {7, 5, 3}, {3, 2, 2}, {9, 0, 2} };
    vector<int> avail = { 3, 3, 2 };

    // Calculate Need
    vector<vector<int>> need(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            need[i][j] = maxv[i][j] - alloc[i][j];
        }
    }

    // Print Matrices
    cout << "--- Initial State ---\n";
    cout << "Available Resources (R0, R1, R2): " << avail[0] << " " << avail[1] << " " << avail[2] << "\n";
    cout << "Process | Allocation | Max | Need\n";
    for (int i = 0; i < n; ++i) {
        cout << "P" << i << "      | (" << alloc[i][0] << ", " << alloc[i][1] << ", " << alloc[i][2] << ") | ("
             << maxv[i][0] << ", " << maxv[i][1] << ", " << maxv[i][2] << ") | ("
             << need[i][0] << ", " << need[i][1] << ", " << need[i][2] << ")\n";
    }

    vector<int> safeSeq;
    if (isSafe(n, m, alloc, need, avail, safeSeq)) {
        cout << "\n[SUCCESS] System is in a SAFE state.\n";
        cout << "Safe Sequence: ";
        for (size_t i = 0; i < safeSeq.size(); ++i) {
            cout << "P" << safeSeq[i];
            if (i + 1 < safeSeq.size()) cout << " -> ";
        }
        cout << "\n";
    } else {
        cout << "\n[ALERT] System is NOT in a safe state (POTENTIAL DEADLOCK).\n";
    }
}


//MODULE 2b: Producer-Consumer Problem (Mutex + Condition Variable)

queue<int> buffer;
const int BUFFER_SIZE = 5;

mutex bufferMutex;
condition_variable bufferNotFull;
condition_variable bufferNotEmpty;

void producer() {
    for (int item = 1; item <= 10; item++) {
        unique_lock<mutex> lock(bufferMutex);

        // Wait if buffer is full
        bufferNotFull.wait(lock, [] {
            return buffer.size() < BUFFER_SIZE;
        });

        buffer.push(item);
        cout << "Producer produced: " << item << endl;

        lock.unlock();
        bufferNotEmpty.notify_one();

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void consumer() {
    for (int i = 1; i <= 10; i++) {
        unique_lock<mutex> lock(bufferMutex);

        // Wait if buffer is empty
        bufferNotEmpty.wait(lock, [] {
            return !buffer.empty();
        });

        int item = buffer.front();
        buffer.pop();
        cout << "Consumer consumed: " << item << endl;

        lock.unlock();
        bufferNotFull.notify_one();

        this_thread::sleep_for(chrono::milliseconds(800));
    }
}

void runProducerConsumerModule() {
    printHeader("Producer Consumer Problem (Using Mutex + Condition Variable)");

    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    cout << "\nProducer-Consumer execution completed safely.\n";
}

// MODULE 2b : Producer Consumer WITHOUT Synchronization

vector<int> unsafeBuffer;
const int UNSAFE_BUFFER_SIZE = 5;

void unsafeProducer() {
    for (int item = 1; item <= 10; item++) {
        // No check for buffer size
        unsafeBuffer.push_back(item);

        cout << "[Producer] Produced: " << item
             << " | Buffer size: " << unsafeBuffer.size() << endl;

        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void unsafeConsumer() {
    for (int i = 1; i <= 10; i++) {
        if (!unsafeBuffer.empty()) {
            int item = unsafeBuffer.back();
            unsafeBuffer.pop_back();

            cout << "[Consumer] Consumed: " << item
                 << " | Buffer size: " << unsafeBuffer.size() << endl;
        } else {
            cout << "[Consumer] Buffer EMPTY! \n";
        }

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void runUnsafeProducerConsumer() {
    printHeader("Producer Consumer WITHOUT Synchronization (UNSAFE)");

    unsafeBuffer.clear();

    thread p(unsafeProducer);
    thread c(unsafeConsumer);

    p.join();
    c.join();

    cout << "\nResult: Data inconsistency due to race condition.\n";
}


// Main Controller
void runModule2() {
    int choice;
    do {
        cout << "\n===== MODULE 2: OS CONCEPTS DEMO =====\n";
        cout << "1. IPC: Parent <-> Child Pipe Demo\n";
        cout << "2. Multithreading: Race Condition / Mutex Demo\n";
        cout << "3. Deadlock Safety Check (Banker's Algorithm - Example Data)\n";
        cout << "4. Benchmark: Single vs Multi-Threaded Encryption\n";
        cout << "5. Producer Consumer Problem with Synchronization\n";
        cout << "6. Producer Consumer Problem without Synchronization (UNSAFE)\n";
        cout << "0. Exit Module\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                runPipeIPC();
                break;
            case 2:
                runMultithreadingModule();
                break;
            case 3:
                runBankersAlgorithm();
                break;
            case 4:
                runEncryptionBenchmark();
                break;
            case 5:
                runProducerConsumerModule();
                break;
            case 6:
                runUnsafeProducerConsumer();
                break;
            case 0:
                cout << "Exiting Module. Thank you!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}
