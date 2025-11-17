#include <stdio.h>
#include <stdlib.h>

typedef struct CQueue {
    int front, size;
    int rear;
    int* arr;
    }CQueue;

CQueue* createQ(unsigned capacity) {
    CQueue* q = (CQueue*)malloc(sizeof(CQueue));
    if (q == NULL) {  // Check malloc success
        return NULL;
        }

    q->size = capacity;
    q->rear = -1; q->front = -1;
    q->arr = (int*)malloc(sizeof(int) * capacity);
    if (q->arr == NULL) {
        free(q);
        return NULL;
        }
    return q;
    }

int isEmpty(CQueue* q) {
    return (q->front == -1);
    // this q->front == (q->rear + 1) % q->size cond is for full and hence when no element remain in quque we initialize it to -1;
    }

int isFull(CQueue* q) {
    return (q->front == (q->rear + 1) % q->size);// even covers the case where rear is at end and front is at 0
    }

void enqueue(CQueue* q, int ele) {
    if (q->front == (q->rear + 1) % q->size) {
        printf("Queue is full! Cannot insert %d\n", ele);
        return;
        }
    if (q->front == -1) {
        q->front = 0;
        }
    q->rear = (q->rear + 1) % q->size;  // Circular increment
    q->arr[q->rear] = ele;
    printf("Inserted: %d\n", ele);
    }

int dequeue(CQueue* q) {
    if (q->front == -1) {
        printf("Queue is Empty");
        return -1;
        }
    int ele = q->arr[q->front];
    if (q->front == q->rear) {
        q->front = -1; q->rear = -1;
        }
    else {
        q->front = (q->front + 1) % q->size;
        }
    printf("Deleted: %d\n", ele);

    return ele;
    }

int front(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty! No front element.\n");
        return -1;
        }
    return q->arr[q->front];
    }

int rear(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty! No rear element.\n");
        return -1;
        }
    return q->arr[q->rear];
    }

void display(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
        }
    printf("Queue elements: ");
    int i = q->front;
    while (1) {
        printf("%d ", q->arr[i]);
        if (i == q->rear)break;
        i = (i + 1) % q->size;  // Circular increment
        }
    printf("\n");
    }

int* minMax(CQueue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot find min and max.\n");
        return NULL;
        }
    int* minMaxArr = (int*)malloc(2 * sizeof(int));
    if (minMaxArr == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
        }
    minMaxArr[0] = q->arr[q->front];  // min
    minMaxArr[1] = q->arr[q->front];  // max

    int i = q->front;
    while (1) {
        if (q->arr[i] < minMaxArr[0]) {
            minMaxArr[0] = q->arr[i];
            }
        if (q->arr[i] > minMaxArr[1]) {
            minMaxArr[1] = q->arr[i];
            }
        if (i == q->rear) break;//last elment done
        i = (i + 1) % q->size;
        }
    return minMaxArr;
    }

void freeQueue(CQueue* q) {
    if (q) {
        if (q->arr) {
            free(q->arr);
            }
        free(q);
        }
    }

// Example usage
int main() {
    int capacity, choice, ele, result;
    int* minMaxValues;
    printf("Enter the size of the circular queue: ");
    scanf("%d", &capacity);
    CQueue* q = createQ(capacity);
    if (q == NULL) {
        printf("Failed to create queue. Exiting.\n");
        return -1;
        }

    do {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Front\n");
        printf("5. Rear\n");
        printf("6. Min & Max\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
                case 1:
                    printf("Enter element to enqueue: ");
                    scanf("%d", &ele);
                    enqueue(q, ele);
                    break;
                case 2:
                    result = dequeue(q);
                    break;
                case 3:
                    display(q);
                    break;
                case 4:
                    result = front(q);
                    if (!isEmpty(q))
                        printf("Front element: %d\n", result);
                    break;
                case 5:
                    result = rear(q);
                    if (!isEmpty(q))
                        printf("Rear element: %d\n", result);
                    break;
                case 6:
                    minMaxValues = minMax(q);
                    if (minMaxValues != NULL) {
                        printf("Min: %d, Max: %d\n", minMaxValues[0], minMaxValues[1]);
                        free(minMaxValues);
                        }
                    break;
                case 7:
                    printf("Exiting...\n");
                    break;
                default:
                    printf("Invalid choice! Try again.\n");
            }
        } while (choice != 7);

    freeQueue(q);
    return 0;
    }