#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    };

struct Node* front = NULL;
struct Node* rear = NULL;

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
    }

int isEmpty() {
    return (front == NULL);
    }

void enqueue(int data) {
    struct Node* newNode = createNode(data);

    if (isEmpty()) {
        front = newNode;
        rear = newNode;
        }
    else {
        rear->next = newNode;
        rear = newNode;
        }
    printf("Enqueued %d.\n", data);
    }

int dequeue() {
    if (isEmpty()) {
        printf("Queue Underflow: Cannot dequeue.\n");
        return -1;
        }

    struct Node* temp = front;
    int dequeuedData = temp->data;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
        }

    free(temp);
    printf("Dequeued %d.\n", dequeuedData);
    return dequeuedData;
    }

void displayFront() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        }
    else {
        printf("Front element is: %d\n", front->data);
        }
    }

void displayRear() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        }
    else {
        printf("Rear element is: %d\n", rear->data);
        }
    }

void displayQueue() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        return;
        }
    struct Node* temp = front;
    printf("Queue (front to rear): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

int main() {
    printf("--- Enqueueing ---\n");
    enqueue(10);
    enqueue(20);
    enqueue(30);

    printf("\n--- Displaying ---\n");
    displayFront();
    displayRear();
    displayQueue();

    printf("\n--- Dequeueing ---\n");
    dequeue();

    printf("\n--- Displaying Again ---\n");
    displayFront();
    displayRear();
    displayQueue();

    printf("\n--- Emptying Queue ---\n");
    dequeue();
    dequeue();

    printf("\n--- Testing Empty ---\n");
    dequeue();
    displayFront();
    displayRear();
    displayQueue();

    return 0;
    }