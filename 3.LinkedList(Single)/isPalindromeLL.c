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

struct Node* reverseList(struct Node* head) {
    struct Node* prev = NULL, * current = head, * next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
        }
    return prev;
    }

int isPalindrome(struct Node* head) {
    if (head == NULL || head->next == NULL) {
        return 1;
        }

    struct Node* slow = head, * fast = head;
    struct Node* prev_slow = head;
    struct Node* midNode = NULL;
    struct Node* secondHalf;

    while (fast != NULL && fast->next != NULL) {
        fast = fast->next->next;
        prev_slow = slow;
        slow = slow->next;
        }

    if (fast != NULL) {
        midNode = slow;
        slow = slow->next;
        }

    secondHalf = slow;
    prev_slow->next = NULL;
    secondHalf = reverseList(secondHalf);

    struct Node* p1 = head;
    struct Node* p2 = secondHalf;
    int result = 1;

    while (p1 != NULL && p2 != NULL) {
        if (p1->data != p2->data) {
            result = 0;
            break;
            }
        p1 = p1->next;
        p2 = p2->next;
        }

    secondHalf = reverseList(secondHalf);
    if (midNode != NULL) {
        prev_slow->next = midNode;
        midNode->next = secondHalf;
        }
    else {
        prev_slow->next = secondHalf;
        }

    return result;
    }

void displayList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
        }
    printf("NULL\n");
    }

int main() {
    struct Node* list1 = NULL;
    insertEnd(&list1, 1);
    insertEnd(&list1, 2);
    insertEnd(&list1, 1);

    printf("List 1: ");
    displayList(list1);
    printf("Is Palindrome: %d\n", isPalindrome(list1));

    struct Node* list2 = NULL;
    insertEnd(&list2, 1);
    insertEnd(&list2, 2);
    insertEnd(&list2, 3);

    printf("\nList 2: ");
    displayList(list2);
    printf("Is Palindrome: %d\n", isPalindrome(list2));

    struct Node* list3 = NULL;
    insertEnd(&list3, 1);
    insertEnd(&list3, 2);
    insertEnd(&list3, 2);
    insertEnd(&list3, 1);

    printf("\nList 3: ");
    displayList(list3);
    printf("Is Palindrome: %d\n", isPalindrome(list3));

    return 0;
    }