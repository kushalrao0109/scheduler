#include <stdio.h>

struct Process {
    int id;        // Process ID
    int burst;     // Burst time (distance)
    int priority;  // Priority (based on shortest distance)
    int waiting;   // Waiting time
    int turnaround;// Turnaround time
};

void shortestDistanceFirst(struct Process p[], int n) {
    struct Process temp;
    
    // Sort processes based on priority (shortest burst = highest priority)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].burst > p[j].burst) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate waiting time and turnaround time
    p[0].waiting = 0;
    p[0].turnaround = p[0].burst;
    
    for (int i = 1; i < n; i++) {
        p[i].waiting = p[i-1].waiting + p[i-1].burst;
        p[i].turnaround = p[i].waiting + p[i].burst;
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter burst time (distance) for process %d: ", i + 1);
        scanf("%d", &p[i].burst);
        p[i].priority = p[i].burst; // Priority = shortest distance
    }

    shortestDistanceFirst(p, n);

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t\t%d\t\t%d\n", p[i].id, p[i].burst, p[i].waiting, p[i].turnaround);
    }

    // Calculate averages
    float avgWait = 0, avgTurnaround = 0;
    for (int i = 0; i < n; i++) {
        avgWait += p[i].waiting;
        avgTurnaround += p[i].turnaround;
    }
    avgWait /= n;
    avgTurnaround /= n;

    printf("\nAverage Waiting Time = %.2f", avgWait);
    printf("\nAverage Turnaround Time = %.2f\n", avgTurnaround);

    return 0;
}
