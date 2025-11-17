#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    };

struct Node* stack[STACK_SIZE];
int top = -1;

void push(struct Node* node) {
    if (top >= STACK_SIZE - 1) {
        printf("Stack Overflow\n");
        return;
        }
    stack[++top] = node;
    }

struct Node* pop() {
    if (top < 0) {
        return NULL;
        }
    return stack[top--];
    }

int isStackEmpty() {
    return (top == -1);
    }

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
    }

void inorderNonRecursive(struct Node* root) {
    struct Node* current = root;
    top = -1;

    while (current != NULL || !isStackEmpty()) {
        while (current != NULL) {
            push(current);
            current = current->left;
            }

        current = pop();
        if (current != NULL) {
            printf("%d ", current->data);
            current = current->right;
            }
        }
    printf("\n");
    }

int main() {
    struct Node* root = createNode(10);
    root->left = createNode(5);
    root->right = createNode(15);
    root->left->left = createNode(3);
    root->left->right = createNode(7);
    root->right->left = createNode(12);
    root->right->right = createNode(20);

    printf("--- Non-Recursive Inorder Traversal ---\n");
    inorderNonRecursive(root);

    return 0;
    }