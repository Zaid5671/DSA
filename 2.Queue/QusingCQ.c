#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

int queue[MAX_SIZE];
int front = -1;
int rear = -1;

int isFull() {
    if ((front == 0 && rear == MAX_SIZE - 1) || (rear == (front - 1) % (MAX_SIZE - 1))) {
        return 1;
        }
    return 0;
    }

int isEmpty() {
    if (front == -1) {
        return 1;
        }
    return 0;
    }

void enqueue(int item) {
    if (isFull()) {
        printf("Queue Overflow: Cannot enqueue %d\n", item);
        return;
        }

    if (isEmpty()) {
        front = 0;
        rear = 0;
        }
    else {
        rear = (rear + 1) % MAX_SIZE;
        }

    queue[rear] = item;
    printf("Enqueued: %d\n", item);
    }

int dequeue() {
    if (isEmpty()) {
        printf("Queue Underflow: Cannot dequeue\n");
        return -1;
        }

    int item = queue[front];

    if (front == rear) {
        front = -1;
        rear = -1;
        }
    else {
        front = (front + 1) % MAX_SIZE;
        }

    printf("Dequeued: %d\n", item);
    return item;
    }

int getFront() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        return -1;
        }
    return queue[front];
    }

int getRear() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        return -1;
        }
    return queue[rear];
    }

void display() {
    if (isEmpty()) {
        printf("Queue is empty.\n");
        return;
        }
    printf("Queue: ");
    int i = front;
    if (front <= rear) {
        while (i <= rear)
            printf("%d ", queue[i++]);
        }
    else {
        while (i < MAX_SIZE)
            printf("%d ", queue[i++]);
        i = 0;
        while (i <= rear)
            printf("%d ", queue[i++]);
        }
    printf("\n");
    }


int main() {
    printf("--- Enqueueing ---\n");
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);

    display();
    printf("Front element is: %d\n", getFront());
    printf("Rear element is: %d\n", getRear());

    printf("\n--- Dequeueing ---\n");
    dequeue();
    dequeue();

    display();
    printf("Front element is: %d\n", getFront());
    printf("Rear element is: %d\n", getRear());

    printf("\n--- Enqueueing (Circular) ---\n");
    enqueue(50);
    enqueue(60);

    display();
    printf("Front element is: %d\n", getFront());
    printf("Rear element is: %d\n", getRear());

    printf("\n--- Testing Full --- \n");
    enqueue(70);
    display();
    enqueue(80);

    printf("\n--- Emptying Queue --- \n");
    dequeue();
    dequeue();
    dequeue();
    dequeue();
    dequeue();

    printf("\n--- Testing Empty --- \n");
    dequeue();
    printf("Front element is: %d\n", getFront());
    printf("Rear element is: %d\n", getRear());

    return 0;
    }