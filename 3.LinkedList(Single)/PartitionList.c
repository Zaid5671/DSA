#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    };

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
    }

void insertEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
        }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
        }
    temp->next = newNode;
    }

void displayList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

struct Node* partition(struct Node* head, int x) {
    if (head == NULL) {
        return NULL;
        }

    struct Node* lessHead = createNode(0);
    struct Node* lessTail = lessHead;

    struct Node* greaterHead = createNode(0);
    struct Node* greaterTail = greaterHead;

    struct Node* current = head;

    while (current != NULL) {
        if (current->data < x) {
            lessTail->next = current;
            lessTail = lessTail->next;
            }
        else {
            greaterTail->next = current;
            greaterTail = greaterTail->next;
            }
        current = current->next;
        }

    greaterTail->next = NULL;
    lessTail->next = greaterHead->next;

    struct Node* newHead = lessHead->next;

    free(lessHead);
    free(greaterHead);

    return newHead;
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 1);
    insertEnd(&list1, 5);
    insertEnd(&list1, 3);
    insertEnd(&list1, 2);
    insertEnd(&list1, 4);
    insertEnd(&list1, 2);

    int x = 3;

    printf("Original List: ");
    displayList(list1);
    printf("Partitioning around x = %d\n", x);

    list1 = partition(list1, x);

    printf("Partitioned List: ");
    displayList(list1);

    return 0;
    }