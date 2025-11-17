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

struct Node* swapPairs(struct Node* head) {
    struct Node* dummy = createNode(0);
    dummy->next = head;
    struct Node* prev = dummy;
    struct Node* current = head;

    while (current != NULL && current->next != NULL) {
        struct Node* first = current;
        struct Node* second = current->next;

        prev->next = second;
        first->next = second->next;
        second->next = first;

        prev = first;
        current = first->next;
        }

    head = dummy->next;
    free(dummy);
    return head;
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 1);
    insertEnd(&list1, 2);
    insertEnd(&list1, 3);
    insertEnd(&list1, 4);

    printf("Original List 1: ");
    displayList(list1);
    list1 = swapPairs(list1);
    printf("Swapped List 1: ");
    displayList(list1);

    printf("\n");

    struct Node* list2 = NULL;
    insertEnd(&list2, 1);
    insertEnd(&list2, 2);
    insertEnd(&list2, 3);

    printf("Original List 2: ");
    displayList(list2);
    list2 = swapPairs(list2);
    printf("Swapped List 2: ");
    displayList(list2);

    return 0;
    }