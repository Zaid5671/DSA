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

void deleteDuplicates(struct Node* head) {
    if (head == NULL) {
        return;
        }

    struct Node* current = head;

    while (current != NULL && current->next != NULL) {
        if (current->data == current->next->data) {
            struct Node* temp = current->next;
            current->next = temp->next;
            free(temp);
            }
        else {
            current = current->next;
            }
        }
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 1);
    insertEnd(&list1, 1);
    insertEnd(&list1, 2);

    printf("Original List 1: ");
    displayList(list1);
    deleteDuplicates(list1);
    printf("Cleaned List 1: ");
    displayList(list1);

    printf("\n");

    struct Node* list2 = NULL;
    insertEnd(&list2, 1);
    insertEnd(&list2, 1);
    insertEnd(&list2, 2);
    insertEnd(&list2, 3);
    insertEnd(&list2, 3);
    insertEnd(&list2, 3);
    insertEnd(&list2, 4);

    printf("Original List 2: ");
    displayList(list2);
    deleteDuplicates(list2);
    printf("Cleaned List 2: ");
    displayList(list2);

    return 0;
    }