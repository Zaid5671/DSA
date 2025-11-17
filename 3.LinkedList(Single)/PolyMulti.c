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

    if (*head == NULL || exp > (*head)->exp) {
        newNode->next = *head;
        *head = newNode;
        return;
        }

    struct PolyNode* temp = *head;
    while (temp->next != NULL && temp->next->exp > exp) {
        temp = temp->next;
        }

    if (temp->next != NULL && temp->next->exp == exp) {
        temp->next->coeff += coeff;
        if (temp->next->coeff == 0) {
            struct PolyNode* toDelete = temp->next;
            temp->next = toDelete->next;
            free(toDelete);
            }
        }
    else {
        newNode->next = temp->next;
        temp->next = newNode;
        }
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

struct PolyNode* polyMultiply(struct PolyNode* p1, struct PolyNode* p2) {
    struct PolyNode* result = NULL;
    struct PolyNode* tempP1 = p1;

    while (tempP1 != NULL) {
        struct PolyNode* tempResult = NULL;
        struct PolyNode* tempP2 = p2;

        while (tempP2 != NULL) {
            int newCoeff = tempP1->coeff * tempP2->coeff;
            int newExp = tempP1->exp + tempP2->exp;

            struct PolyNode* tempTail = tempResult;
            if (tempResult == NULL) {
                tempResult = createPolyNode(newCoeff, newExp);
                }
            else {
                while (tempTail->next != NULL) tempTail = tempTail->next;
                tempTail->next = createPolyNode(newCoeff, newExp);
                }

            tempP2 = tempP2->next;
            }

        struct PolyNode* newResult = polyAdd(result, tempResult);

        struct PolyNode* tempFree, * curr = result;
        while (curr) { tempFree = curr; curr = curr->next; free(tempFree); }

        curr = tempResult;
        while (curr) { tempFree = curr; curr = curr->next; free(tempFree); }

        result = newResult;
        tempP1 = tempP1->next;
        }

    return result;
    }

int main() {
    struct PolyNode* poly1 = NULL;
    insertPolyTerm(&poly1, 2, 1);
    insertPolyTerm(&poly1, 1, 0);

    struct PolyNode* poly2 = NULL;
    insertPolyTerm(&poly2, 1, 1);
    insertPolyTerm(&poly2, 3, 0);

    printf("Polynomial 1: ");
    displayPoly(poly1);
    printf("Polynomial 2: ");
    displayPoly(poly2);

    struct PolyNode* product = polyMultiply(poly1, poly2);
    printf("Product: ");
    displayPoly(product);

    return 0;
    }