#include<stdio.h>
#include<stdlib.h>

typedef struct ListNode {
    int val;
    struct ListNode* next;
    } ListNode;

// Function prototypes
ListNode* CreateLL(int val, ListNode* next);
void add(ListNode** head, int ele);
void display(ListNode* head);
void displayReverse(ListNode* head);
void swap(ListNode** head, int val1, int val2);
void freeList(ListNode* head);
void insertAtAnyPosition(ListNode** head, int val, int pos);
void deleteAtAnyPosition(ListNode** head, int pos);
void reverseLL(ListNode** head);
void removeDuplicates(ListNode** head);

ListNode* CreateLL(int val, ListNode* next) {
    ListNode* head = (ListNode*)malloc(sizeof(ListNode));
    if (head == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
        }
    head->next = next;
    head->val = val;
    return head;
    }

void add(ListNode** head, int ele) {//need pointer to pointer to change value of head
    ListNode* toAdd = CreateLL(ele, NULL);
    if (toAdd == NULL) return; // Handle memory allocation failure

    if (*head == NULL) {
        *head = toAdd;
        return;
        }

    ListNode* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
        }
    temp->next = toAdd;
    }

void display(ListNode* head) {
    // we don't need temp variable here because it's the copy of head that we are using
    while (head != NULL) {
        printf("%d->", head->val);
        head = head->next;
        if (head == NULL) {
            printf("NULL");
            }
        }
    printf("\n");
    }

void displayReverse(ListNode* head) {
    if (!head) {
        printf("NULL\n");
        return;
        }
    // collect recursively
    if (head->next == NULL) {
        printf("NULL->%d", head->val);
        return;
        }
    displayReverse(head->next);
    printf("->%d", head->val);
    }

void insertAtAnyPosition(ListNode** head, int val, int pos) {
    if (pos < 0) {
        printf("Invalid position! Position must be non-negative.\n");
        return;
        }
    ListNode* node = CreateLL(val, NULL);
    if (!node) return;

    if (pos == 0 || *head == NULL) {
        node->next = *head;
        *head = node;
        return;
        }
    // traverse to node just before desired position or end
    ListNode* curr = *head;
    int idx = 0;
    while (curr->next != NULL && idx < pos - 1) {
        curr = curr->next;
        idx++;
        }
    // insert after curr (either in middle or at end if pos beyond length)
    if (idx < pos - 1) {
        printf("Position beyond length; inserted at end.\n");
        }
    node->next = curr->next;
    curr->next = node;
    }

void deleteAtAnyPosition(ListNode** head, int pos) {
    if (*head == NULL || pos < 0) {
        printf("Invalid position or empty list!\n");
        return;
        }

    ListNode* temp = *head;

    if (pos == 0) {
        *head = temp->next; // Change head
        free(temp);        // Free old head
        return;
        }

    // Find previous node of the node to be deleted
    for (int i = 0; temp != NULL && i < pos - 1; i++) {
        temp = temp->next;
        }

    // If position is more than number of nodes
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of bounds!\n");
        return;
        }

    // Node temp->next is the node to be deleted
    ListNode* toDelete = temp->next;
    temp->next = toDelete->next; // Unlink the node from linked list
    free(toDelete);              // Free memory
    }

void swap(ListNode** head, int val1, int val2) {
    ListNode* temp = *head;
    ListNode* ele1 = NULL;
    ListNode* ele2 = NULL;

    while (temp != NULL) {
        if (temp->val == val1) {
            ele1 = temp;
            }
        if (temp->val == val2) {
            ele2 = temp;
            }
        temp = temp->next;
        }
    if (ele1 == NULL || ele2 == NULL) {
        printf("One or both values not found!\n");
        return;
        }
    //Swap
    int temp1 = ele1->val;
    ele1->val = ele2->val;
    ele2->val = temp1;
    display(*head);
    }


void freeList(ListNode* head) {
    ListNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
        }
    }

void reverseLL(ListNode** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return; // Empty list or single node
        }

    ListNode* prev = NULL;
    ListNode* current = *head;
    ListNode* next = NULL;

    while (current != NULL) {
        next = current->next;  // Store next node
        current->next = prev;  // Reverse the link
        prev = current;        // Move prev forward
        current = next;        // Move current forward
        }

    *head = prev; // Update head to point to new first node
    printf("Linked list has been reversed.\n");
    }

void removeDuplicates(ListNode** head) {
    if (!head || !*head) {
        printf("List is empty!\n");
        return;
    }

    ListNode* current = *head;
    
    while (current != NULL && current->next != NULL) {
        if (current->val == current->next->val) {
            // Found duplicate - remove next node
            ListNode* duplicate = current->next;
            current->next = duplicate->next;
            free(duplicate);
            // Don't advance current, check again in case of multiple duplicates
        } else {
            // No duplicate found, move to next node
            current = current->next;
        }
    }
    printf("Duplicates removed successfully.\n");
}


int main() {
    ListNode* head = NULL;
    int choice, n, val, i, val1, val2, pos;

    while (1) {
        printf("\n--- Linked List Menu ---\n");
        printf("1. Create Linked List\n");
        printf("2. Add Element (append)\n");
        printf("3. Display List\n");
        printf("4. Display List in Reverse\n");
        printf("5. Swap Two Values\n");
        printf("6. Insert at Position\n");
        printf("7. Delete at Position\n");
        printf("8. Reverse Linked List\n");
        printf("9. Remove duplicates\n");
        printf("10. Free List and Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
            }

        switch (choice) {
                case 1:
                    freeList(head);
                    head = NULL;
                    printf("Enter the length of the linked list: ");
                    n = -1;
                    while (n <= 0) {
                        if (scanf("%d", &n) != 1) {
                            printf("Invalid input.\n");
                            return 1;
                            }
                        if (n <= 0) printf("Linked list length must be positive!\nTry Again: ");
                        }
                    printf("Enter %d elements:\n", n);
                    for (i = 0; i < n; i++) {
                        scanf("%d", &val);
                        add(&head, val);
                        }
                    printf("Linked List created.\n");
                    break;
                case 2:
                    printf("Enter value to add: ");
                    scanf("%d", &val);
                    add(&head, val);
                    printf("Element added.\n");
                    break;
                case 3:
                    printf("Linked List: ");
                    display(head);
                    break;
                case 4:
                    printf("Linked List in Reverse: ");
                    displayReverse(head);
                    printf("\n");
                    break;
                case 5:
                    printf("Enter two values to swap: ");
                    scanf("%d %d", &val1, &val2);
                    swap(&head, val1, val2);
                    break;
                case 6:
                    printf("Enter value and position: ");
                    scanf("%d %d", &val, &pos);
                    insertAtAnyPosition(&head, val, pos);
                    break;
                case 7:
                    printf("Enter position to delete: ");
                    scanf("%d", &pos);
                    deleteAtAnyPosition(&head, pos);
                    break;
                case 8:
                    reverseLL(&head);
                    break;
                case 9:
                    removeDuplicates(&head);
                    display(head);
                    break;
                case 10:
                    freeList(head);
                    printf("List freed. Exiting.\n");
                    return 0;
                default:
                    printf("Invalid choice! Try again.\n");
            }
        }
    }