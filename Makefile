all:
	g++ -std=c++17 -pthread -o os_simulator main.cpp module1_scheduling.cpp module2_process_ipc.cpp module3_memory.cpp

clean:
	rm -f os_simulator