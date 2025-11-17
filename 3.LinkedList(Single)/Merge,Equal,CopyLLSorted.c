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

void insertSorted(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL || (*head)->data >= data) {
        newNode->next = *head;
        *head = newNode;
        return;
        }
    struct Node* current = *head;
    while (current->next != NULL && current->next->data < data) {
        current = current->next;
        }
    newNode->next = current->next;
    current->next = newNode;
    }

void displayList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

struct Node* mergeSorted(struct Node* l1, struct Node* l2) {
    struct Node* dummy = createNode(0);
    struct Node* tail = dummy;

    while (l1 != NULL && l2 != NULL) {
        if (l1->data < l2->data) {
            tail->next = l1;
            l1 = l1->next;
            }
        else {
            tail->next = l2;
            l2 = l2->next;
            }
        tail = tail->next;
        }

    if (l1 != NULL) {
        tail->next = l1;
        }
    else {
        tail->next = l2;
        }

    struct Node* mergedHead = dummy->next;
    free(dummy);
    return mergedHead;
    }

int isEqual(struct Node* l1, struct Node* l2) {
    while (l1 != NULL && l2 != NULL) {
        if (l1->data != l2->data) {
            return 0;
            }
        l1 = l1->next;
        l2 = l2->next;
        }
    return (l1 == NULL && l2 == NULL);
    }

struct Node* copyList(struct Node* head) {
    struct Node* dummy = createNode(0);
    struct Node* tail = dummy;
    struct Node* current = head;

    while (current != NULL) {
        tail->next = createNode(current->data);
        tail = tail->next;
        current = current->next;
        }

    struct Node* newHead = dummy->next;
    free(dummy);
    return newHead;
    }

int main() {
    struct Node* list1 = NULL;
    insertSorted(&list1, 10);
    insertSorted(&list1, 20);
    insertSorted(&list1, 40);

    struct Node* list2 = NULL;
    insertSorted(&list2, 5);
    insertSorted(&list2, 15);
    insertSorted(&list2, 30);

    printf("List 1: ");
    displayList(list1);
    printf("List 2: ");
    displayList(list2);

    printf("\n--- Copying List 1 ---\n");
    struct Node* list1Copy = copyList(list1);
    printf("List 1 Copy: ");
    displayList(list1Copy);

    printf("\n--- Checking Equality ---\n");
    printf("List 1 == List 2? %d\n", isEqual(list1, list2));
    printf("List 1 == List 1 Copy? %d\n", isEqual(list1, list1Copy));

    printf("\n--- Merging Lists ---\n");
    struct Node* merged = mergeSorted(list1, list2);
    printf("Merged List: ");
    displayList(merged);

    return 0;
    }