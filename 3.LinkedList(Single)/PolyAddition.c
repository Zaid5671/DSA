#include <stdio.h>
#include <stdlib.h>

struct PolyNode {
    int coeff;
    int exp;
    struct PolyNode* next;
    };

struct PolyNode* createPolyNode(int coeff, int exp) {
    struct PolyNode* newNode = (struct PolyNode*)malloc(sizeof(struct PolyNode));
    newNode->coeff = coeff;
    newNode->exp = exp;
    newNode->next = NULL;
    return newNode;
    }

void insertPolyTerm(struct PolyNode** head, int coeff, int exp) {
    if (coeff == 0) return;

    struct PolyNode* newNode = createPolyNode(coeff, exp);
    if (*head == NULL) {
        *head = newNode;
        return;
        }
    struct PolyNode* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
        }
    temp->next = newNode;
    }

void displayPoly(struct PolyNode* head) {
    if (head == NULL) {
        printf("0\n");
        return;
        }
    struct PolyNode* temp = head;
    while (temp != NULL) {
        printf("(%dx^%d)", temp->coeff, temp->exp);
        if (temp->next != NULL) {
            printf(" + ");
            }
        temp = temp->next;
        }
    printf("\n");
    }

struct PolyNode* polyAdd(struct PolyNode* p1, struct PolyNode* p2) {
    struct PolyNode* resultHead = NULL;
    struct PolyNode* resultTail = NULL;

    while (p1 != NULL || p2 != NULL) {
        int newCoeff, newExp;

        if (p1 == NULL) {
            newCoeff = p2->coeff;
            newExp = p2->exp;
            p2 = p2->next;
            }
        else if (p2 == NULL) {
            newCoeff = p1->coeff;
            newExp = p1->exp;
            p1 = p1->next;
            }
        else {
            if (p1->exp > p2->exp) {
                newCoeff = p1->coeff;
                newExp = p1->exp;
                p1 = p1->next;
                }
            else if (p2->exp > p1->exp) {
                newCoeff = p2->coeff;
                newExp = p2->exp;
                p2 = p2->next;
                }
            else {
                newCoeff = p1->coeff + p2->coeff;
                newExp = p1->exp;
                p1 = p1->next;
                p2 = p2->next;
                }
            }

        if (newCoeff != 0) {
            struct PolyNode* newNode = createPolyNode(newCoeff, newExp);
            if (resultHead == NULL) {
                resultHead = newNode;
                resultTail = newNode;
                }
            else {
                resultTail->next = newNode;
                resultTail = newNode;
                }
            }
        }
    return resultHead;
    }

int main() {
    struct PolyNode* poly1 = NULL;
    insertPolyTerm(&poly1, 5, 2);
    insertPolyTerm(&poly1, 4, 1);
    insertPolyTerm(&poly1, 2, 0);

    struct PolyNode* poly2 = NULL;
    insertPolyTerm(&poly2, -5, 1);
    insertPolyTerm(&poly2, -5, 0);

    printf("Polynomial 1: ");
    displayPoly(poly1);
    printf("Polynomial 2: ");
    displayPoly(poly2);

    struct PolyNode* sum = polyAdd(poly1, poly2);
    printf("Sum: ");
    displayPoly(sum);

    return 0;
    }