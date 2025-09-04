#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PROCESSES 10
#define TIME_QUANTUM 2

// Structure for process
typedef struct Process {
    int pid;           // Process ID
    int priority;      // Priority (lower number = higher priority)
    int burst_time;    // Burst time
    int arrival_time;  // Arrival time
    int remaining_time; // Remaining burst time
    int completion_time; // Completion time
    int turnaround_time; // Turnaround time
    int waiting_time;   // Waiting time
    bool completed;     // Process completion status
} Process;

// Structure for priority queue node
typedef struct PriorityNode {
    Process* process;
    struct PriorityNode* next;
} PriorityNode;

// Structure for priority queue
typedef struct PriorityQueue {
    PriorityNode* front;
    PriorityNode* rear;
    int size;
} PriorityQueue;

// Function prototypes
PriorityQueue* createPriorityQueue();
bool isEmpty(PriorityQueue* queue);
void enqueuePriority(PriorityQueue* queue, Process* process);
Process* dequeuePriority(PriorityQueue* queue);
void displayProcesses(Process processes[], int n);
void calculateTimes(Process processes[], int n);
void roundRobinPriority(Process processes[], int n, int quantum);
void displayResults(Process processes[], int n);
void displayGanttChart(Process processes[], int n, int total_time);

int main() {
    int n = 4; // Number of processes
    Process processes[MAX_PROCESSES];
    
    // Initialize processes with given priorities
    int priorities[] = {100, 40, 90, 70};
    int burst_times[] = {8, 6, 4, 10}; // Example burst times
    
    printf("=== Round Robin with Priority-Based Scheduling ===\n\n");
    
    // Initialize processes
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        processes[i].priority = priorities[i];
        processes[i].burst_time = burst_times[i];
        processes[i].arrival_time = 0; // All processes arrive at time 0
        processes[i].remaining_time = burst_times[i];
        processes[i].completed = false;
        processes[i].completion_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
    }
    
    printf("Initial Process Details:\n");
    printf("PID | Priority | Burst Time | Arrival Time\n");
    printf("----|----------|------------|-------------\n");
    for (int i = 0; i < n; i++) {
        printf(" %2d |    %3d   |     %2d     |      %2d     \n", 
               processes[i].pid, processes[i].priority, 
               processes[i].burst_time, processes[i].arrival_time);
    }
    
    printf("\nPriority Order (Lower number = Higher priority):\n");
    for (int i = 0; i < n; i++) {
        printf("P%d (Priority: %d) ", processes[i].pid, processes[i].priority);
        if (i < n - 1) printf("-> ");
    }
    printf("\n\n");
    
    // Execute Round Robin with Priority
    roundRobinPriority(processes, n, TIME_QUANTUM);
    
    // Calculate completion, turnaround, and waiting times
    calculateTimes(processes, n);
    
    // Display results
    displayResults(processes, n);
    
    return 0;
}

// Create a new priority queue
PriorityQueue* createPriorityQueue() {
    PriorityQueue* queue = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (queue == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

// Check if queue is empty
bool isEmpty(PriorityQueue* queue) {
    return (queue->front == NULL);
}

// Enqueue process based on priority (lower priority number = higher priority)
void enqueuePriority(PriorityQueue* queue, Process* process) {
    PriorityNode* newNode = (PriorityNode*)malloc(sizeof(PriorityNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    newNode->process = process;
    newNode->next = NULL;
    
    // If queue is empty
    if (isEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    }
    // If new process has higher priority (lower priority number)
    else if (process->priority < queue->front->process->priority) {
        newNode->next = queue->front;
        queue->front = newNode;
    }
    // If new process has lower priority
    else if (process->priority > queue->rear->process->priority) {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    // Insert in middle based on priority
    else {
        PriorityNode* current = queue->front;
        PriorityNode* prev = NULL;
        
        // Find position to insert based on priority
        while (current != NULL && current->process->priority <= process->priority) {
            prev = current;
            current = current->next;
        }
        
        // Insert after prev
        newNode->next = prev->next;
        prev->next = newNode;
        
        // Update rear if inserting at end
        if (newNode->next == NULL) {
            queue->rear = newNode;
        }
    }
    
    queue->size++;
}

// Dequeue process from front of priority queue
Process* dequeuePriority(PriorityQueue* queue) {
    if (isEmpty(queue)) {
        return NULL;
    }
    
    PriorityNode* temp = queue->front;
    Process* process = temp->process;
    
    queue->front = queue->front->next;
    
    // If queue becomes empty
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->size--;
    
    return process;
}

// Round Robin scheduling with priority
void roundRobinPriority(Process processes[], int n, int quantum) {
    PriorityQueue* readyQueue = createPriorityQueue();
    int current_time = 0;
    int completed_processes = 0;
    
    printf("=== Round Robin Execution (Time Quantum: %d) ===\n", quantum);
    printf("Time | Process | Priority | Remaining Time | Action\n");
    printf("-----|---------|----------|----------------|--------\n");
    
    // Add all processes to ready queue initially
    for (int i = 0; i < n; i++) {
        enqueuePriority(readyQueue, &processes[i]);
    }
    
    while (completed_processes < n) {
        if (!isEmpty(readyQueue)) {
            Process* current_process = dequeuePriority(readyQueue);
            
            printf("%4d |   P%-2d   |    %3d   |       %2d       | ", 
                   current_time, current_process->pid, 
                   current_process->priority, current_process->remaining_time);
            
            // Execute process for time quantum or remaining time
            int execution_time = (current_process->remaining_time < quantum) ? 
                                current_process->remaining_time : quantum;
            
            current_process->remaining_time -= execution_time;
            current_time += execution_time;
            
            if (current_process->remaining_time <= 0) {
                // Process completed
                current_process->completed = true;
                current_process->completion_time = current_time;
                completed_processes++;
                printf("Completed\n");
            } else {
                // Process not completed, add back to ready queue
                enqueuePriority(readyQueue, current_process);
                printf("Preempted (Remaining: %d)\n", current_process->remaining_time);
            }
        } else {
            // No processes in ready queue
            current_time++;
        }
    }
    
    printf("\nAll processes completed at time: %d\n\n", current_time);
    
    // Clean up
    free(readyQueue);
}

// Calculate completion, turnaround, and waiting times
void calculateTimes(Process processes[], int n) {
    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

// Display final results
void displayResults(Process processes[], int n) {
    printf("=== Final Results ===\n");
    printf("PID | Priority | Burst | Arrival | Completion | Turnaround | Waiting\n");
    printf("----|----------|-------|---------|------------|------------|--------\n");
    
    int total_turnaround = 0, total_waiting = 0;
    
    for (int i = 0; i < n; i++) {
        printf(" %2d |    %3d   |   %2d  |    %2d    |     %2d      |     %2d      |   %2d  \n",
               processes[i].pid, processes[i].priority, processes[i].burst_time,
               processes[i].arrival_time, processes[i].completion_time,
               processes[i].turnaround_time, processes[i].waiting_time);
        
        total_turnaround += processes[i].turnaround_time;
        total_waiting += processes[i].waiting_time;
    }
    
    printf("\n=== Performance Metrics ===\n");
    printf("Average Turnaround Time: %.2f\n", (float)total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", (float)total_waiting / n);
    printf("Total Execution Time: %d\n", processes[n-1].completion_time);
    
    // Display priority-based execution order
    printf("\n=== Priority-Based Execution Order ===\n");
    printf("Processes were executed in priority order: ");
    for (int i = 0; i < n; i++) {
        printf("P%d (Priority: %d)", processes[i].pid, processes[i].priority);
        if (i < n - 1) printf(" -> ");
    }
    printf("\n");
    
    printf("\nNote: Within each priority level, Round Robin scheduling was applied\n");
    printf("with a time quantum of %d time units.\n", TIME_QUANTUM);
}


