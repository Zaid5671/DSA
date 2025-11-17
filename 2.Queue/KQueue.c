#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define k 4

int arr[MAX_SIZE];
int front[k];
int rear[k];
int next[MAX_SIZE];
int freeSlot;

void kQueuesInit() {
    freeSlot = 0;
    int i;

    for (i = 0; i < k; i++) {
        front[i] = -1;
        rear[i] = -1;
        }

    for (i = 0; i < MAX_SIZE - 1; i++) {
        next[i] = i + 1;
        }
    next[MAX_SIZE - 1] = -1;
    }

int isFull() {
    return (freeSlot == -1);
    }

int isEmpty(int qn) {
    if (qn < 0 || qn >= k) return 1;
    return (front[qn] == -1);
    }

void enqueue(int x, int qn) {
    if (qn < 0 || qn >= k) {
        printf("Invalid queue number %d\n", qn);
        return;
        }

    if (isFull()) {
        printf("Array is full. Cannot enqueue.\n");
        return;
        }

    int newSlot = freeSlot;
    freeSlot = next[newSlot];

    arr[newSlot] = x;
    next[newSlot] = -1;

    if (isEmpty(qn)) {
        front[qn] = newSlot;
        rear[qn] = newSlot;
        }
    else {
        next[rear[qn]] = newSlot;
        rear[qn] = newSlot;
        }
    printf("Enqueued %d to queue %d\n", x, qn);
    }

int dequeue(int qn) {
    if (qn < 0 || qn >= k) {
        printf("Invalid queue number %d\n", qn);
        return -1;
        }

    if (isEmpty(qn)) {
        printf("Queue %d is empty. Cannot dequeue.\n", qn);
        return -1;
        }

    int oldFront = front[qn];
    int item = arr[oldFront];

    front[qn] = next[oldFront];

    if (front[qn] == -1) {
        rear[qn] = -1;
        }

    next[oldFront] = freeSlot;
    freeSlot = oldFront;

    printf("Dequeued %d from queue %d\n", item, qn);
    return item;
    }

void displayq(int qn) {
    if (qn < 0 || qn >= k) {
        printf("Invalid queue number %d\n", qn);
        return;
        }

    if (isEmpty(qn)) {
        printf("Queue %d is empty.\n", qn);
        return;
        }

    printf("Queue %d: ", qn);
    int i = front[qn];
    while (i != -1) {
        printf("%d ", arr[i]);
        i = next[i];
        }
    printf("\n");
    }

void displayAll() {
    printf("--- Displaying all %d queues ---\n", k);
    for (int i = 0; i < k; i++) {
        displayq(i);
        }
    printf("-------------------------------\n");
    }

int main() {
    kQueuesInit();

    printf("--- Enqueueing --- \n");
    enqueue(10, 0);
    enqueue(20, 0);
    enqueue(100, 2);
    enqueue(30, 0);
    enqueue(200, 2);
    enqueue(555, 1);
    enqueue(300, 2);

    displayAll();

    printf("\n--- Dequeueing --- \n");
    dequeue(0);
    dequeue(2);
    dequeue(1);

    displayAll();

    printf("\n--- Enqueueing Again --- \n");
    enqueue(40, 0);
    enqueue(400, 2);

    displayAll();

    printf("\n--- Emptying Queues --- \n");
    dequeue(0);
    dequeue(0);
    dequeue(0);

    dequeue(1);

    dequeue(2);
    dequeue(2);
    dequeue(2);

    displayAll();

    return 0;
    }