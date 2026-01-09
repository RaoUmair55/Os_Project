
# OS Concepts Simulator (OS_Simulator)

An educational C++ simulator demonstrating classic operating systems concepts. The simulator is organized into three interactive modules covering CPU scheduling, inter-process communication (IPC) & concurrency, and memory allocation strategies.

Key Goals
- Provide hands-on, console-based simulations for teaching and experimentation.
- Keep modules small and easy to modify for lab assignments or demonstrations.
- Show algorithm behavior with textual output and simple Gantt-chart-style timelines.

Repository Layout (important files)
- `main.cpp` — program entry and text-based menu that launches modules.
- `module1_scheduling.cpp` / `module1_scheduling.h` — CPU scheduling algorithms: FCFS, SJF (non-preemptive), SRTF (preemptive SJF), Round Robin (time quantum).
- `module2_process_ipc.cpp` / `module2_process_ipc.h` — IPC demos and concurrency: pipe-based parent/child IPC, race condition vs mutex, Banker's algorithm safety check, producer-consumer (with/without synchronization), and a multithreading encryption benchmark.
- `module3_memory.cpp` / `module3_memory.h` — Memory allocation simulators: First Fit, Best Fit, Worst Fit using a set of fixed-size blocks.
- `Makefile` — build rules (produces `os_simulator`).

Build requirements
- A C++ toolchain that supports C++17 (example: `g++`) and `make`.
- The project uses `-pthread` for threading support.

Build

```bash
make
```

This produces the executable `os_simulator` in the repository root.

Run

```bash
./os_simulator
```

The program displays a top-level menu with three modules. Choose a module number to enter its interactive menu. Example top-level menu (from `main.cpp`):

1. Module 1: CPU Scheduling Simulator
2. Module 2: Process Management & IPC
3. Module 3: Memory Allocation Simulator
0. Exit

Module summaries and usage
- Module 1 — CPU Scheduling (`runModule1()`)
	- Algorithms: FCFS, SJF (non-preemptive), SRTF (preemptive), Round Robin (user-specified quantum).
	- Interaction: enter number of processes, then for each process provide arrival time and burst time.
	- Output: per-process completion/turnaround/waiting times and a simple Gantt chart timeline.

- Module 2 — Process / IPC / Concurrency (`runModule2()`)
	- IPC demo: parent writes to a pipe, child reads and converts message to uppercase.
	- Multithreading demo: shows the effect of race conditions vs mutex-protected increments.
	- Banker's algorithm: runs a sample safety check with example matrices and prints safe sequence or alerts.
	- Producer-consumer: two variants — one with `mutex` + `condition_variable`, one intentionally unsafe to demonstrate data races.
	- Encryption benchmark: generates ~50MB of data and compares single-threaded vs 4-threaded Caesar-cipher-style encryption to illustrate parallel speedups (may be CPU/memory intensive).

- Module 3 — Memory Allocation (`runModule3()`)
	- Initial memory layout: five fixed blocks (sizes 100, 500, 200, 300, 600 in the current code).
	- Allocation strategies: First Fit, Best Fit, Worst Fit. Enter a process ID and required size to test allocation.
	- You can display the current memory map or reset memory to initial state.

Notes & tips
- The code is interactive — inputs are read from stdin. Invalid input is handled minimally (the top-level menu handles non-integer input by clearing the stream).
- The encryption benchmark allocates a ~50MB buffer; ensure the environment has sufficient memory before running that specific demo.
- Thread examples use `std::thread`, `std::mutex`, and `std::condition_variable`.

Extending the project
- Add or modify algorithms by editing the corresponding `module*.cpp` and `module*.h` files and then rebuilding with `make`.
- Keep prints and I/O minimal if you plan to add automated tests.

Contributing
- Fork the repository, create feature branches for changes, and open pull requests with clear descriptions and (where applicable) short tests or example usage.

Troubleshooting
- If build fails, ensure `g++` is installed and up to date. Example on Debian/Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
```

- If the encryption benchmark crashes for lack of memory, skip that demo or increase available resources.

License
- No license file is present in the repository. Add a `LICENSE` file if you want to publish under a specific license.

Contact
- Repository: RaoUmair55/Os_Project


