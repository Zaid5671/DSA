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

void preorderNonRecursive(struct Node* root) {
    if (root == NULL) {
        return;
        }

    top = -1;
    push(root);

    while (!isStackEmpty()) {
        struct Node* current = pop();
        if (current != NULL) {
            printf("%d ", current->data);

            if (current->right) {
                push(current->right);
                }
            if (current->left) {
                push(current->left);
                }
            }
        }
    printf("\n");
    }

int main() {
    struct Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    printf("--- Non-Recursive Preorder Traversal ---\n");
    preorderNonRecursive(root);

    return 0;
    }