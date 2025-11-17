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

struct Node* createRecursive() {
    int data;
    printf("Enter data (-1 to end): ");
    scanf("%d", &data);

    if (data == -1) {
        return NULL;
        }

    struct Node* newNode = createNode(data);
    newNode->next = createRecursive();
    return newNode;
    }

void displayRecursive(struct Node* head) {
    if (head == NULL) {
        printf("NULL\n");
        return;
        }
    printf("%d -> ", head->data);
    displayRecursive(head->next);
    }

int lengthRecursive(struct Node* head) {
    if (head == NULL) {
        return 0;
        }
    return 1 + lengthRecursive(head->next);
    }

struct Node* reverseRecursive(struct Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
        }

    struct Node* newHead = reverseRecursive(head->next);

    head->next->next = head;
    head->next = NULL;

    return newHead;
    }

int main() {
    struct Node* list = NULL;

    printf("--- Create List ---\n");
    list = createRecursive();

    printf("\n--- Display List ---\n");
    displayRecursive(list);

    printf("\n--- Get Length ---\n");
    printf("Length: %d\n", lengthRecursive(list));

    printf("\n--- Reverse List ---\n");
    list = reverseRecursive(list);
    printf("Reversed: ");
    displayRecursive(list);

    return 0;
    }