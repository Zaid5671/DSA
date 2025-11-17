#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    };

struct Node* top = NULL;

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
    }

void push(int data) {
    struct Node* newNode = createNode(data);
    newNode->next = top;
    top = newNode;
    printf("Pushed %d onto the stack.\n", data);
    }

int pop() {
    if (top == NULL) {
        printf("Stack Underflow: Cannot pop.\n");
        return -1;
        }
    struct Node* temp = top;
    int poppdData = temp->data;
    top = top->next;
    free(temp);

    printf("Popped %d from the stack.\n", poppdData);
    return poppdData;
    }

void displayTop() {
    if (top == NULL) {
        printf("Stack is empty.\n");
        }
    else {
        printf("Top element is: %d\n", top->data);
        }
    }

void displayStack() {
    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
        }
    struct Node* temp = top;
    printf("Stack (top to bottom): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

int main() {
    printf("--- Pushing ---\n");
    push(10);
    push(20);
    push(30);

    printf("\n--- Displaying ---\n");
    displayTop();
    displayStack();

    printf("\n--- Popping ---\n");
    pop();

    printf("\n--- Displaying Again ---\n");
    displayTop();
    displayStack();

    printf("\n--- Emptying Stack ---\n");
    pop();
    pop();

    printf("\n--- Testing Empty ---\n");
    pop();
    displayTop();
    displayStack();

    return 0;
    }