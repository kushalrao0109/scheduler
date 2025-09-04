#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure for queue node
typedef struct Node {
    int data;
    int priority;
    struct Node* next;
} Node;

// Structure for priority queue
typedef struct PriorityQueue {
    Node* front;
    Node* rear;
    int size;
} PriorityQueue;

// Function prototypes
PriorityQueue* createPriorityQueue();
bool isEmpty(PriorityQueue* queue);
void enqueue(PriorityQueue* queue, int data, int priority);
int dequeue(PriorityQueue* queue);
void display(PriorityQueue* queue);
void clearQueue(PriorityQueue* queue);
int getSize(PriorityQueue* queue);
void displayMenu();

int main() {
    PriorityQueue* queue = createPriorityQueue();
    int choice, data, priority;
    
    printf("=== Priority-Based FIFO Queue Implementation ===\n\n");
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                printf("Enter priority (1-Highest, 5-Lowest): ");
                scanf("%d", &priority);
                if (priority >= 1 && priority <= 5) {
                    enqueue(queue, data, priority);
                    printf("Element enqueued successfully!\n");
                } else {
                    printf("Invalid priority! Please enter 1-5.\n");
                }
                break;
                
            case 2:
                if (!isEmpty(queue)) {
                    data = dequeue(queue);
                    printf("Dequeued element: %d\n", data);
                } else {
                    printf("Queue is empty!\n");
                }
                break;
                
            case 3:
                if (!isEmpty(queue)) {
                    printf("Queue contents:\n");
                    display(queue);
                } else {
                    printf("Queue is empty!\n");
                }
                break;
                
            case 4:
                printf("Queue size: %d\n", getSize(queue));
                break;
                
            case 5:
                if (isEmpty(queue)) {
                    printf("Queue is empty.\n");
                } else {
                    printf("Queue is not empty.\n");
                }
                break;
                
            case 6:
                clearQueue(queue);
                printf("Queue cleared successfully!\n");
                break;
                
            case 7:
                printf("Exiting program...\n");
                clearQueue(queue);
                free(queue);
                return 0;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    }
    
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

// Enqueue element with priority
void enqueue(PriorityQueue* queue, int data, int priority) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    newNode->data = data;
    newNode->priority = priority;
    newNode->next = NULL;
    
    // If queue is empty
    if (isEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    }
    // If new element has higher priority (lower number = higher priority)
    else if (priority < queue->front->priority) {
        newNode->next = queue->front;
        queue->front = newNode;
    }
    // If new element has lower priority
    else if (priority > queue->rear->priority) {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    // Insert in middle based on priority
    else {
        Node* current = queue->front;
        Node* prev = NULL;
        
        // Find position to insert based on priority
        while (current != NULL && current->priority <= priority) {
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

// Dequeue element (FIFO for same priority)
int dequeue(PriorityQueue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }
    
    Node* temp = queue->front;
    int data = temp->data;
    
    queue->front = queue->front->next;
    
    // If queue becomes empty
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->size--;
    
    return data;
}

// Display queue contents
void display(PriorityQueue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    
    Node* current = queue->front;
    int position = 1;
    
    printf("Position | Data | Priority\n");
    printf("---------|------|----------\n");
    
    while (current != NULL) {
        printf("   %2d    |  %2d  |    %d     \n", 
               position++, current->data, current->priority);
        current = current->next;
    }
    printf("\n");
}

// Clear the entire queue
void clearQueue(PriorityQueue* queue) {
    while (!isEmpty(queue)) {
        dequeue(queue);
    }
}

// Get current queue size
int getSize(PriorityQueue* queue) {
    return queue->size;
}

// Display menu options
void displayMenu() {
    printf("\n--- Menu ---\n");
    printf("1. Enqueue element\n");
    printf("2. Dequeue element\n");
    printf("3. Display queue\n");
    printf("4. Get queue size\n");
    printf("5. Check if empty\n");
    printf("6. Clear queue\n");
    printf("7. Exit\n");
}

