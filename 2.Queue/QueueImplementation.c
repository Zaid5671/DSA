#include <stdio.h>
#include <stdlib.h>
struct LQueue
    {
    int front, rear, size;
    int curr_size;//to know the curr size of list
    int* arr;//array pointer to store elements
    };
// Function to create a queue using malloc
struct LQueue* createQueue(int capacity)
    {
    struct LQueue* queue = (struct LQueue*)malloc(sizeof(struct LQueue));
    queue->size = capacity;//initial capacity allocated
    queue->curr_size = 0;
    queue->front = -1;
    queue->rear = -1;
    queue->arr = (int*)malloc(capacity * sizeof(int));
    return queue;
    }
// Check if the queue is full
int isFull(struct LQueue* queue)
    {
    return queue->rear == queue->size - 1;
    }
// Check if the queue is empty
int isEmpty(struct LQueue* queue)
    {
    return queue->front == -1 || queue->front > queue->rear;
    }
// Insert element into the queue
void enqueue(struct LQueue* queue, int value)
    {
    if (isFull(queue))
        {
        printf("Queue is full! Cannot insert %d\n", value);
        return;
        }
    if (queue->front == -1) // First element
        queue->front = 0;
    queue->rear++;
    queue->arr[queue->rear] = value;
    queue->curr_size++;
    printf("Inserted: %d\n", value);
    }
// Delete element from the queue
int dequeue(struct LQueue* queue)
    {
    if (isEmpty(queue))
        {
        printf("Queue is empty! Cannot delete.\n");
        return -1;
        }
    printf("Deleted: %d\n", queue->arr[queue->front]);
    int ele = queue->arr[queue->front];
    queue->front++;
    queue->curr_size--;
    return ele;
    }
// Display the queue
void display(struct LQueue* queue)
    {
    if (isEmpty(queue))
        {
        printf("Queue is empty!\n");
        return;
        }
    printf("Queue elements: ");
    for (int i = queue->front; i <= queue->rear; i++)
        {
        printf("%d ", queue->arr[i]);
        }
    printf("\n");
    }

int* minMax(struct LQueue* q) {
    int min = 99999999;
    int max = -99999999;
    int* mMarr = (int*)malloc(2 * sizeof(int));
    for (int i = q->front; i <= q->rear; i++) {
        if (q->arr[i] > max) {
            max = q->arr[i];
            }
        if (q->arr[i] < min) {
            min = q->arr[i];
            }
        }
    mMarr[0] = min;
    mMarr[1] = max;
    return mMarr;
    }
int main()
    {
    int capacity, choice, value;
    int* result;
    printf("Enter the size of the queue: ");
    scanf("%d", &capacity);
    struct LQueue* queue = createQueue(capacity);
    while (1)
        {
        printf("\n--- Queue Menu ---\n");
        printf("1. Insert (Enqueue)\n");
        printf("2. Delete (Dequeue)\n");
        printf("3. Display\n");
        printf("4. Find Min Max\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
            {
                case 1:
                    printf("Enter value to insert: ");
                    scanf("%d", &value);
                    enqueue(queue, value);
                    break;
                case 2:
                    printf("%d", dequeue(queue));
                    break;
                case 3:
                    display(queue);
                    break;
                case 4:
                    result = minMax(queue);
                    if (result != NULL) {
                        printf("Min: %d, Max: %d\n", result[0], result[1]);
                        free(result);  // Don't forget to free the memory
                        }
                    break;
                case 5:
                    free(queue->arr);
                    free(queue);
                    printf("Exiting...\n");
                    exit(0);
                default:
                    printf("Invalid choice! Try again.\n");
            }
        }



    return 0;


    }