#include <stdio.h>
#include <stdlib.h>

struct DNode {
    int data;
    struct DNode* next;
    struct DNode* prev;
    };

struct DNode* createDNode(int data) {
    struct DNode* newNode = (struct DNode*)malloc(sizeof(struct DNode));
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
    }

void insertFront(struct DNode** head, int data) {
    struct DNode* newNode = createDNode(data);
    newNode->next = *head;
    if (*head != NULL) {
        (*head)->prev = newNode;
        }
    *head = newNode;
    printf("Inserted %d at the front.\n", data);
    }

void insertEnd(struct DNode** head, int data) {
    struct DNode* newNode = createDNode(data);
    if (*head == NULL) {
        *head = newNode;
        printf("Inserted %d at the end (list was empty).\n", data);
        return;
        }
    struct DNode* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
        }
    temp->next = newNode;
    newNode->prev = temp;
    printf("Inserted %d at the end.\n", data);
    }

void deleteElement(struct DNode** head, int key) {
    if (*head == NULL) {
        printf("List is empty. Cannot delete.\n");
        return;
        }

    struct DNode* temp = *head;

    while (temp != NULL && temp->data != key) {
        temp = temp->next;
        }

    if (temp == NULL) {
        printf("Element %d not found in the list.\n", key);
        return;
        }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
        }
    else {
        *head = temp->next;
        }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
        }

    printf("Deleted element %d.\n", temp->data);
    free(temp);
    }

void displayList(struct DNode* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
        }
    struct DNode* temp = head;
    printf("List (forward): NULL <- ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        if (temp->next != NULL) {
            printf("<-> ");
            }
        temp = temp->next;
        }
    printf("-> NULL\n");
    }

int main() {
    struct DNode* head = NULL;
    int choice, data, key;

    while (1) {
        printf("\n--- Doubly Linked List Menu ---\n");
        printf("1. Create (Insert at End)\n");
        printf("2. Display\n");
        printf("3. Insert an element (at Front)\n");
        printf("4. Delete an element (by value)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
            }

        switch (choice) {
                case 1:
                    printf("Enter data to insert at end: ");
                    scanf("%d", &data);
                    insertEnd(&head, data);
                    break;
                case 2:
                    displayList(head);
                    break;
                case 3:
                    printf("Enter data to insert at front: ");
                    scanf("%d", &data);
                    insertFront(&head, data);
                    break;
                case 4:
                    printf("Enter element value to delete: ");
                    scanf("%d", &key);
                    deleteElement(&head, key);
                    break;
                case 5:
                    printf("Exiting...\n");
                    exit(0);
                default:
                    printf("Invalid choice. Please try again.\n");
            }
        }

    return 0;
    }