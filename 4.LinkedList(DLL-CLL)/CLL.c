#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Typedef for Circular Linked List Node
typedef struct Node {
    int data;
    struct Node* next;
    } Node;

// Function prototypes
Node* createNode(int data);
void insertAtBeginning(Node** head, int data);
void insertAtEnd(Node** head, int data);
void insertAtPosition(Node** head, int data, int position);
void deleteAtBeginning(Node** head);
void deleteAtEnd(Node** head);
void deleteAtPosition(Node** head, int position);
void deleteByValue(Node** head, int value);
void display(Node* head);
void displayReverse(Node* head, Node* start, bool firstCall);
int search(Node* head, int value);
int getLength(Node* head);
bool isEmpty(Node* head);
void reverseList(Node** head);
bool hasLoop(Node* head);
Node* detectLoopStart(Node* head);
void breakLoop(Node** head);
void freeList(Node** head);

// Create a new node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return NULL;
        }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
    }

// Insert at the beginning of CLL
void insertAtBeginning(Node** head, int data) {
    Node* newNode = createNode(data);
    if (!newNode) return;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode; // Point to itself
        return;
        }

    // Find the last node
    Node* last = *head;
    while (last->next != *head) {
        last = last->next;
        }

    newNode->next = *head;
    last->next = newNode;
    *head = newNode;
    }

// Insert at the end of CLL
void insertAtEnd(Node** head, int data) {
    Node* newNode = createNode(data);
    if (!newNode) return;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode; // Point to itself
        return;
        }

    // Find the last node
    Node* last = *head;
    while (last->next != *head) {
        last = last->next;
        }

    newNode->next = *head;
    last->next = newNode;
    }

// Insert at a specific position (0-indexed)
void insertAtPosition(Node** head, int data, int position) {
    if (position < 0) {
        printf("Invalid position!\n");
        return;
        }

    if (position == 0) {
        insertAtBeginning(head, data);
        return;
        }

    Node* newNode = createNode(data);
    if (!newNode) return;

    if (*head == NULL) {
        printf("List is empty. Inserting at beginning.\n");
        *head = newNode;
        newNode->next = newNode;
        return;
        }

    Node* current = *head;
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
        if (current == *head) {
            printf("Position out of bounds. Inserting at end.\n");
            free(newNode);
            insertAtEnd(head, data);
            return;
            }
        }

    newNode->next = current->next;
    current->next = newNode;
    }

// Delete from the beginning
void deleteAtBeginning(Node** head) {
    if (*head == NULL) {
        printf("List is empty!\n");
        return;
        }

    if ((*head)->next == *head) {
        // Only one node
        free(*head);
        *head = NULL;
        return;
        }

    // Find the last node
    Node* last = *head;
    while (last->next != *head) {
        last = last->next;
        }

    Node* temp = *head;
    *head = (*head)->next;
    last->next = *head;
    free(temp);
    }

// Delete from the end
void deleteAtEnd(Node** head) {
    if (*head == NULL) {
        printf("List is empty!\n");
        return;
        }

    if ((*head)->next == *head) {
        // Only one node
        free(*head);
        *head = NULL;
        return;
        }

    // Find the second last node
    Node* secondLast = *head;
    while (secondLast->next->next != *head) {
        secondLast = secondLast->next;
        }

    Node* last = secondLast->next;
    secondLast->next = *head;
    free(last);
    }

// Delete at a specific position (0-indexed)
void deleteAtPosition(Node** head, int position) {
    if (*head == NULL) {
        printf("List is empty!\n");
        return;
        }

    if (position < 0) {
        printf("Invalid position!\n");
        return;
        }

    if (position == 0) {
        deleteAtBeginning(head);
        return;
        }

    Node* current = *head;
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
        if (current->next == *head) {
            printf("Position out of bounds!\n");
            return;
            }
        }

    Node* nodeToDelete = current->next;
    current->next = nodeToDelete->next;
    free(nodeToDelete);
    }

// Delete by value (first occurrence)
void deleteByValue(Node** head, int value) {
    if (*head == NULL) {
        printf("List is empty!\n");
        return;
        }

    // If head node contains the value
    if ((*head)->data == value) {
        deleteAtBeginning(head);
        return;
        }

    Node* current = *head;
    do {
        if (current->next->data == value) {
            Node* nodeToDelete = current->next;
            current->next = nodeToDelete->next;
            free(nodeToDelete);
            printf("Value %d deleted.\n", value);
            return;
            }
        current = current->next;
        } while (current != *head);

    printf("Value %d not found in the list.\n", value);
    }

// Display the circular linked list
void display(Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
        }

    Node* current = head;
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", current->data);
        current = current->next;
        } while (current != head);
    printf("(back to %d)\n", head->data);
    }

// Display in reverse order (recursive)
void displayReverse(Node* head, Node* start, bool firstCall) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
        }

    if (firstCall) {
        printf("Reverse: ");
        start = head;
        }

    if (head->next == start) {
        printf("%d", head->data);
        return;
        }

    displayReverse(head->next, start, false);
    printf(" -> %d", head->data);
    }

// Search for a value in the list
int search(Node* head, int value) {
    if (head == NULL) {
        return -1;
        }

    Node* current = head;
    int position = 0;

    do {
        if (current->data == value) {
            return position;
            }
        current = current->next;
        position++;
        } while (current != head);

    return -1;
    }

// Get the length of the list
int getLength(Node* head) {
    if (head == NULL) {
        return 0;
        }

    Node* current = head;
    int count = 0;

    do {
        count++;
        current = current->next;
        } while (current != head);

    return count;
    }

// Check if the list is empty
bool isEmpty(Node* head) {
    return head == NULL;
    }

// Reverse the circular linked list
void reverseList(Node** head) {
    if (*head == NULL || (*head)->next == *head) {
        return; // Empty list or single node
        }

    Node* prev = NULL;
    Node* current = *head;
    Node* next = NULL;
    Node* originalHead = *head;

    do {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
        } while (current != originalHead);

    // Fix the circular connection
    originalHead->next = prev;
    *head = prev;

    printf("Circular linked list reversed.\n");
    }

// Floyd's Cycle Detection Algorithm
bool hasLoop(Node* head) {
    if (head == NULL || head->next == NULL) {
        return false;
        }

    Node* slow = head;
    Node* fast = head;

    do {
        slow = slow->next;
        fast = fast->next;
        if (fast != NULL) {
            fast = fast->next;
            }
        } while (fast != NULL && fast != slow);

    return (fast == slow);
    }

// Detect the start of the loop (for general loops, not just circular lists)
Node* detectLoopStart(Node* head) {
    if (!hasLoop(head)) {
        return NULL;
        }

    Node* slow = head;
    Node* fast = head;

    // Find meeting point
    do {
        slow = slow->next;
        fast = fast->next->next;
        } while (slow != fast);

    // Move slow to head and keep fast at meeting point
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
        }

    return slow; // Start of loop
    }

// Break the loop (convert CLL to linear LL)
void breakLoop(Node** head) {
    if (*head == NULL) {
        printf("List is empty!\n");
        return;
        }

    if ((*head)->next == *head) {
        // Single node circular list
        (*head)->next = NULL;
        printf("Loop broken. Single node now points to NULL.\n");
        return;
        }

    // Find the last node
    Node* last = *head;
    while (last->next != *head) {
        last = last->next;
        }

    last->next = NULL;
    printf("Loop broken. Circular list converted to linear list.\n");
    }

// Free the entire list
void freeList(Node** head) {
    if (*head == NULL) {
        return;
        }

    Node* current = *head;
    Node* next;

    do {
        next = current->next;
        free(current);
        current = next;
        } while (current != *head);

    *head = NULL;
    printf("List freed successfully.\n");
    }

int main() {
    Node* head = NULL;
    int choice, data, position, value;

    while (1) {
        printf("\n=== Circular Linked List Operations ===\n");
        printf("1.  Insert at Beginning\n");
        printf("2.  Insert at End\n");
        printf("3.  Insert at Position\n");
        printf("4.  Delete at Beginning\n");
        printf("5.  Delete at End\n");
        printf("6.  Delete at Position\n");
        printf("7.  Delete by Value\n");
        printf("8.  Display List\n");
        printf("9.  Display Reverse\n");
        printf("10. Search Value\n");
        printf("11. Get Length\n");
        printf("12. Check if Empty\n");
        printf("13. Reverse List\n");
        printf("14. Check for Loop (Floyd's Algorithm)\n");
        printf("15. Detect Loop Start\n");
        printf("16. Break Loop (Convert to Linear)\n");
        printf("17. Free List and Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Exiting.\n");
            break;
            }

        switch (choice) {
                case 1:
                    printf("Enter data: ");
                    scanf("%d", &data);
                    insertAtBeginning(&head, data);
                    printf("Inserted %d at beginning.\n", data);
                    break;

                case 2:
                    printf("Enter data: ");
                    scanf("%d", &data);
                    insertAtEnd(&head, data);
                    printf("Inserted %d at end.\n", data);
                    break;

                case 3:
                    printf("Enter data and position: ");
                    scanf("%d %d", &data, &position);
                    insertAtPosition(&head, data, position);
                    break;

                case 4:
                    deleteAtBeginning(&head);
                    break;

                case 5:
                    deleteAtEnd(&head);
                    break;

                case 6:
                    printf("Enter position: ");
                    scanf("%d", &position);
                    deleteAtPosition(&head, position);
                    break;

                case 7:
                    printf("Enter value to delete: ");
                    scanf("%d", &value);
                    deleteByValue(&head, value);
                    break;

                case 8:
                    display(head);
                    break;

                case 9:
                    displayReverse(head, NULL, true);
                    printf("\n");
                    break;

                case 10:
                    printf("Enter value to search: ");
                    scanf("%d", &value);
                    position = search(head, value);
                    if (position != -1) {
                        printf("Value %d found at position %d.\n", value, position);
                        }
                    else {
                        printf("Value %d not found.\n", value);
                        }
                    break;

                case 11:
                    printf("Length of list: %d\n", getLength(head));
                    break;

                case 12:
                    if (isEmpty(head)) {
                        printf("List is empty.\n");
                        }
                    else {
                        printf("List is not empty.\n");
                        }
                    break;

                case 13:
                    reverseList(&head);
                    break;

                case 14:
                    if (hasLoop(head)) {
                        printf("Loop detected in the list.\n");
                        }
                    else {
                        printf("No loop detected in the list.\n");
                        }
                    break;

                case 15:
                {
                Node* loopStart = detectLoopStart(head);
                if (loopStart) {
                    printf("Loop starts at node with data: %d\n", loopStart->data);
                    }
                else {
                    printf("No loop detected.\n");
                    }
                }
                break;

                case 16:
                    breakLoop(&head);
                    break;

                case 17:
                    freeList(&head);
                    printf("Goodbye!\n");
                    return 0;

                default:
                    printf("Invalid choice! Please try again.\n");
            }
        }

    return 0;
    }
