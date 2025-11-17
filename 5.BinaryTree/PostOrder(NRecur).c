#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    };

struct Node* stack1[STACK_SIZE];
int top1 = -1;
struct Node* stack2[STACK_SIZE];
int top2 = -1;

void push1(struct Node* node) {
    if (top1 >= STACK_SIZE - 1) return;
    stack1[++top1] = node;
    }
struct Node* pop1() {
    if (top1 < 0) return NULL;
    return stack1[top1--];
    }
int isEmpty1() {
    return (top1 == -1);
    }

void push2(struct Node* node) {
    if (top2 >= STACK_SIZE - 1) return;
    stack2[++top2] = node;
    }
struct Node* pop2() {
    if (top2 < 0) return NULL;
    return stack2[top2--];
    }
int isEmpty2() {
    return (top2 == -1);
    }

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
    }

void postorderNonRecursive(struct Node* root) {
    if (root == NULL) {
        return;
        }

    top1 = -1;
    top2 = -1;

    push1(root);

    while (!isEmpty1()) {
        struct Node* current = pop1();
        push2(current);

        if (current->left) {
            push1(current->left);
            }
        if (current->right) {
            push1(current->right);
            }
        }

    while (!isEmpty2()) {
        struct Node* temp = pop2();
        printf("%d ", temp->data);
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

    printf("--- Non-Recursive Postorder Traversal ---\n");
    postorderNonRecursive(root);

    return 0;
    }