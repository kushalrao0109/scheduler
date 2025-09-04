#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Structure for a process
typedef struct {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int waitingTime;
    int turnaroundTime;
    int completionTime;
    int order; // to maintain FIFO inside same priority
} Process;

Process processes[MAX];
int n;

// Function to sort processes by arrival time first (FIFO base)
void sortByArrival(Process p[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].arrivalTime > p[j + 1].arrivalTime) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// Function to simulate Priority + FIFO Scheduling
void priorityFIFO(Process p[], int n) {
    int completed = 0, currentTime = 0, i, j;
    int visited[MAX] = {0};

    printf("\nExecution Order:\n");

    while (completed < n) {
        int idx = -1;
        for (i = 0; i < n; i++) {
            if (!visited[i] && p[i].arrivalTime <= currentTime) {
                if (idx == -1) {
                    idx = i;
                } else {
                    // Choose higher priority
                    if (p[i].priority < p[idx].priority) {
                        idx = i;
                    }
                    // If same priority → FIFO (smaller order)
                    else if (p[i].priority == p[idx].priority &&
                             p[i].order < p[idx].order) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            currentTime++; // No process is ready → idle time
            continue;
        }

        // Execute process
        currentTime += p[idx].burstTime;
        p[idx].completionTime = currentTime;
        p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
        p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
        visited[idx] = 1;
        completed++;

        printf("P%d (priority %d)\n", p[idx].pid, p[idx].priority);
    }
}

// Function to display results
void display(Process p[], int n) {
    int totalWT = 0, totalTAT = 0;
    printf("\n%-5s %-12s %-10s %-10s %-10s %-10s %-10s\n",
           "PID", "Arrival", "Burst", "Priority", "Waiting", "Turnaround", "Completion");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-12d %-10d %-10d %-10d %-10d %-10d\n",
               p[i].pid, p[i].arrivalTime, p[i].burstTime,
               p[i].priority, p[i].waitingTime,
               p[i].turnaroundTime, p[i].completionTime);
        totalWT += p[i].waitingTime;
        totalTAT += p[i].turnaroundTime;
    }

    printf("\nAverage Waiting Time: %.2f", (float)totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", (float)totalTAT / n);
}

// Main function
int main() {
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("\nEnter details for Process %d\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &processes[i].arrivalTime);
        printf("Burst Time: ");
        scanf("%d", &processes[i].burstTime);
        printf("Priority (lower = higher priority): ");
        scanf("%d", &processes[i].priority);
        processes[i].order = i; // To maintain FIFO
    }

    // Sort processes by arrival time initially
    sortByArrival(processes, n);

    // Run Priority + FIFO scheduling
    priorityFIFO(processes, n);

    // Display results
    display(processes, n);

    return 0;
}