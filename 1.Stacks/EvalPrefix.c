#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_SIZE 100

int stack[MAX_SIZE];
int top = -1;

void push(int item) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow.\n");
        exit(1);
        }
    stack[++top] = item;
    }

int pop() {
    if (top < 0) {
        printf("Stack Underflow.\n");
        exit(1);
        }
    return stack[top--];
    }

int evaluatePrefix(char* exp) {
    int i;
    int len = strlen(exp);
    char ch;
    int op1, op2, result;

    for (i = len - 1; i >= 0; i--) {
        ch = exp[i];

        if (isdigit(ch)) {
            push(ch - '0');
            }
        else {
            op1 = pop();
            op2 = pop();

            switch (ch) {
                    case '+':
                        result = op1 + op2;
                        break;
                    case '-':
                        result = op1 - op2;
                        break;
                    case '*':
                        result = op1 * op2;
                        break;
                    case '/':
                        result = op1 / op2;
                        break;
                    case '^':
                        result = 1;
                        for (int j = 0; j < op2; j++) result *= op1;
                        break;
                    default:
                        printf("Invalid operator\n");
                        exit(1);
                }
            push(result);
            }
        }
    return pop();
    }

int main() {
    char exp[MAX_SIZE];
    printf("Enter a prefix expression (e.g., *+235): ");
    scanf("%s", exp);

    int result = evaluatePrefix(exp);
    printf("Result: %d\n", result);

    return 0;
    }