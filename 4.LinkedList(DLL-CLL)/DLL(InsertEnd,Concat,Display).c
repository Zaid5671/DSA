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

void insertEnd(struct DNode** head, int data) {
    struct DNode* newNode = createDNode(data);
    if (*head == NULL) {
        *head = newNode;
        printf("Inserted %d at end (list was empty).\n", data);
        return;
        }

    struct DNode* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
        }

    temp->next = newNode;
    newNode->prev = temp;
    printf("Inserted %d at end.\n", data);
    }

void concatenate(struct DNode** head1, struct DNode** head2) {
    if (head1 == NULL || *head1 == NULL) {
        *head1 = *head2;
        printf("List 1 was empty, it is now List 2.\n");
        *head2 = NULL;
        return;
        }

    if (head2 == NULL || *head2 == NULL) {
        printf("List 2 is empty, nothing to concatenate.\n");
        return;
        }

    struct DNode* temp = *head1;
    while (temp->next != NULL) {
        temp = temp->next;
        }

    temp->next = *head2;
    (*head2)->prev = temp;

    *head2 = NULL;
    printf("Concatenated List 2 to List 1.\n");
    }

void displayList(struct DNode* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
        }
    struct DNode* temp = head;
    struct DNode* last = NULL;

    printf("List (forward): NULL <- ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        if (temp->next != NULL) {
            printf("<-> ");
            }
        last = temp;
        temp = temp->next;
        }
    printf("-> NULL\n");

    printf("List (backward): NULL <- ");
    temp = last;
    while (temp != NULL) {
        printf("%d ", temp->data);
        if (temp->prev != NULL) {
            printf("<-> ");
            }
        temp = temp->prev;
        }
    printf("-> NULL\n");
    }

int main() {
    struct DNode* list1 = NULL;
    insertEnd(&list1, 10);
    insertEnd(&list1, 20);

    printf("\n--- List 1 ---\n");
    displayList(list1);

    struct DNode* list2 = NULL;
    insertEnd(&list2, 30);
    insertEnd(&list2, 40);

    printf("\n--- List 2 ---\n");
    displayList(list2);

    printf("\n--- Concatenating ---\n");
    concatenate(&list1, &list2);

    printf("\n--- Final List 1 ---\n");
    displayList(list1);

    printf("\n--- Final List 2 ---\n");
    displayList(list2);

    return 0;
    }