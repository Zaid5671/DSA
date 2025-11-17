#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    };

struct StackNode {
    int data;
    struct StackNode* next;
    };

void push(struct StackNode** top, int data) {
    struct StackNode* newNode = (struct StackNode*)malloc(sizeof(struct StackNode));
    newNode->data = data;
    newNode->next = *top;
    *top = newNode;
    }

int pop(struct StackNode** top) {
    if (*top == NULL) return -1;
    struct StackNode* temp = *top;
    int poppd = temp->data;
    *top = (*top)->next;
    free(temp);
    return poppd;
    }

int isEmpty(struct StackNode* top) {
    return top == NULL;
    }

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
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    }

void insertFront(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
    }

void displayList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

struct Node* addTwoLists(struct Node* l1, struct Node* l2) {
    struct StackNode* s1 = NULL;
    struct StackNode* s2 = NULL;

    while (l1 != NULL) {
        push(&s1, l1->data);
        l1 = l1->next;
        }
    while (l2 != NULL) {
        push(&s2, l2->data);
        l2 = l2->next;
        }

    struct Node* result = NULL;
    int carry = 0;

    while (!isEmpty(s1) || !isEmpty(s2) || carry) {
        int sum = carry;
        if (!isEmpty(s1)) {
            sum += pop(&s1);
            }
        if (!isEmpty(s2)) {
            sum += pop(&s2);
            }

        carry = sum / 10;
        insertFront(&result, sum % 10);
        }

    return result;
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 7);
    insertEnd(&list1, 2);
    insertEnd(&list1, 3);
    insertEnd(&list1, 3);

    struct Node* list2 = NULL;
    insertEnd(&list2, 5);
    insertEnd(&list2, 7);
    insertEnd(&list2, 4);

    printf("List 1: ");
    displayList(list1);
    printf("List 2: ");
    displayList(list2);

    struct Node* sum = addTwoLists(list1, list2);

    printf("Result: ");
    displayList(sum);

    return 0;
    }