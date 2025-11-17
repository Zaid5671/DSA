#include <stdio.h>
#include <stdlib.h>

#define QUEUE_SIZE 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    };

struct Node* queue[QUEUE_SIZE];
int front = -1, rear = -1;

void enqueue(struct Node* node) {
    if (rear == QUEUE_SIZE - 1) {
        printf("Queue is full.\n");
        return;
        }
    if (front == -1) {
        front = 0;
        }
    rear++;
    queue[rear] = node;
    }

struct Node* dequeue() {
    if (front == -1 || front > rear) {
        printf("Queue is empty.\n");
        return NULL;
        }
    struct Node* node = queue[front];
    front++;
    if (front > rear) {
        front = -1;
        rear = -1;
        }
    return node;
    }

int isQueueEmpty() {
    return (front == -1);
    }

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
    }

struct Node* createRecursive() {
    int data;
    printf("Enter data (-1 for no node): ");
    scanf("%d", &data);

    if (data == -1) {
        return NULL;
        }
    struct Node* newNode = createNode(data);
    printf("Enter left child for %d:\n", data);
    newNode->left = createRecursive();
    printf("Enter right child for %d:\n", data);
    newNode->right = createRecursive();
    return newNode;
    }

void levelOrder(struct Node* root) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
        }

    enqueue(root);

    while (!isQueueEmpty()) {
        struct Node* current = dequeue();
        if (current == NULL) continue;

        printf("%d ", current->data);

        if (current->left != NULL) {
            enqueue(current->left);
            }
        if (current->right != NULL) {
            enqueue(current->right);
            }
        }
    printf("\n");
    }

int main() {
    struct Node* root = NULL;

    printf("--- Create Binary Tree ---\n");
    root = createRecursive();

    printf("\n--- Level-Order Traversal ---\n");
    levelOrder(root);

    return 0;
    }