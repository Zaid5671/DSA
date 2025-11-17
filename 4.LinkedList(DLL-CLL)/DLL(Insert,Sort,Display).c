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

void insertAfter(struct DNode** head, int data, int position) {
    struct DNode* newNode = createDNode(data);
    if (*head == NULL) {
        if (position == 0) {
            *head = newNode;
            printf("Inserted %d at the beginning (position 0)\n", data);
            }
        else {
            printf("List is empty, cannot insert at position %d\n", position);
            free(newNode);
            }
        return;
        }

    if (position == 0) {
        newNode->next = *head;
        if (*head != NULL) (*head)->prev = newNode;
        *head = newNode;
        printf("Inserted %d at position 0\n", data);
        return;
        }

    struct DNode* temp = *head;
    int currentPos = 0;

    while (temp != NULL && currentPos < position) {
        temp = temp->next;
        currentPos++;
        }

    if (temp == NULL && currentPos < position) {
        printf("Position %d is out of bounds.\n", position);
        free(newNode);
        }
    else if (temp == NULL && currentPos == position) {
        struct DNode* last = *head;
        while (last->next != NULL) last = last->next;

        last->next = newNode;
        newNode->prev = last;
        printf("Inserted %d at the end (position %d)\n", data, position);
        }
    else {
        newNode->next = temp;
        newNode->prev = temp->prev;
        if (temp->prev != NULL) {
            temp->prev->next = newNode;
            }
        temp->prev = newNode;

        if (newNode->prev == NULL) *head = newNode;

        printf("Inserted %d after position %d (at %d)\n", data, position - 1, position);
        }
    }

void swapNodes(struct DNode* a, struct DNode* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
    }

void sortList(struct DNode** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;
        }

    int swapped;
    struct DNode* ptr1;
    struct DNode* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = *head;

        while (ptr1->next != lptr) {
            if (ptr1->data > ptr1->next->data) {
                swapNodes(ptr1, ptr1->next);
                swapped = 1;
                }
            ptr1 = ptr1->next;
            }
        lptr = ptr1;
        } while (swapped);
    printf("List has been sorted.\n");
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
    struct DNode* list = NULL;

    insertAfter(&list, 10, 0);
    insertAfter(&list, 30, 1);
    insertAfter(&list, 20, 1);
    insertAfter(&list, 5, 0);

    printf("\nOriginal List:\n");
    displayList(list);

    printf("\nSorting List...\n");
    sortList(&list);

    printf("\nSorted List:\n");
    displayList(list);

    return 0;
    }