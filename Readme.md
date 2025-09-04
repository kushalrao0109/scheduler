🖥️ CPU Scheduling Algorithms in C

This repository contains multiple C implementations of CPU Scheduling Algorithms using different approaches like Priority Scheduling (with FIFO), Priority Queues, Round Robin with Priority, and Shortest Distance First (SJF-like).

📌 Implemented Algorithms
1️⃣ Priority + FIFO Scheduling

Non-preemptive scheduling based on priority.

If two processes have the same priority, FIFO (First In First Out) order is maintained.

Calculates:

Waiting Time

Turnaround Time

Completion Time

Displays average performance metrics.

🔹 Execution Order Example:

P1 (priority 1)
P3 (priority 2)
P2 (priority 3)

2️⃣ Priority-Based FIFO Queue (Data Structure)

Implements a priority queue with FIFO order inside the same priority level.

Features a menu-driven interface:

Enqueue with priority

Dequeue

Display queue

Check size / empty

Clear queue

🔹 Example Menu Output:

--- Menu ---
1. Enqueue element
2. Dequeue element
3. Display queue
4. Get queue size
5. Check if empty
6. Clear queue
7. Exit

3️⃣ Round Robin with Priority Scheduling

Combines Priority Scheduling with Round Robin (time quantum = 2).

Lower priority number = higher priority.

If multiple processes share the same priority, Round Robin is applied.

Displays:

Gantt chart–like execution steps

Completion, Turnaround, and Waiting times

Average metrics

🔹 Execution Example:

Time | Process | Priority | Remaining Time | Action
----------------------------------------------------
0    | P2      |  40      |       6        | Preempted (Remaining: 4)
2    | P2      |  40      |       4        | Completed
...

4️⃣ Shortest Distance First (SJF-like Scheduling)

Simplified version of Shortest Job First Scheduling.

Burst time = distance → shorter distances get higher priority.

Calculates:

Waiting Time

Turnaround Time

Average metrics

🔹 Output Example:

Process Burst Time Waiting Time Turnaround Time
P1      2          0            2
P3      4          2            6
P2      6          6           12

⚙️ Compilation & Execution

Use gcc to compile:

gcc filename.c -o output
./output


Example:

gcc priority_fifo.c -o priority_fifo
./priority_fifo

📊 Performance Metrics

Each scheduling algorithm reports:

Waiting Time (WT): Time a process spends waiting in the ready queue.

Turnaround Time (TAT): Total time from arrival to completion.

Completion Time (CT): Time when the process finishes execution.

Averages: Mean values of WT and TAT.

🚀 Future Enhancements

Add Preemptive Priority Scheduling

Implement Multilevel Queue Scheduling

Add visualization for Gantt Charts

📚 References

Operating System Concepts – Silberschatz, Galvin, Gagne