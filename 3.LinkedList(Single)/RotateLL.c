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

struct Node* rotateRight(struct Node* head, int k) {
    if (head == NULL || head->next == NULL || k == 0) {
        return head;
        }

    int len = 1;
    struct Node* tail = head;
    while (tail->next != NULL) {
        tail = tail->next;
        len++;
        }

    k = k % len;

    if (k == 0) {
        return head;
        }

    tail->next = head;

    struct Node* newTail = head;
    for (int i = 0; i < len - k - 1; i++) {
        newTail = newTail->next;
        }

    struct Node* newHead = newTail->next;
    newTail->next = NULL;

    return newHead;
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 1);
    insertEnd(&list1, 2);
    insertEnd(&list1, 3);
    insertEnd(&list1, 4);
    insertEnd(&list1, 5);

    printf("Original List: ");
    displayList(list1);

    int k1 = 1;
    struct Node* rotated1 = rotateRight(list1, k1);
    printf("Rotated by %d: ", k1);
    displayList(rotated1);

    struct Node* list2 = NULL;
    insertEnd(&list2, 1);
    insertEnd(&list2, 2);
    insertEnd(&list2, 3);
    insertEnd(&list2, 4);
    insertEnd(&list2, 5);

    int k2 = 2;
    struct Node* rotated2 = rotateRight(list2, k2);
    printf("Rotated by %d: ", k2);
    displayList(rotated2);

    return 0;
    }