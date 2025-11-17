#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

char stack[MAX_SIZE];
int top = -1;

void push(char item) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow.\n");
        }
    else {
        top++;
        stack[top] = item;
        }
    }

char pop() {
    if (top < 0) {
        return '\0';
        }
    else {
        char item = stack[top];
        top--;
        return item;
        }
    }

char peek() {
    if (top < 0) {
        return '\0';
        }
    return stack[top];
    }

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
    }

int precedence(char ch) {
    switch (ch) {
            case '^':
                return 3;
            case '*':
            case '/':
                return 2;
            case '+':
            case '-':
                return 1;
            default:
                return 0;
        }
    }

void reverseString(char* str) {
    int length = strlen(str);
    int i = 0, j = length - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
        }
    }

void swapParentheses(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '(') {
            str[i] = ')';
            }
        else if (str[i] == ')') {
            str[i] = '(';
            }
        i++;
        }
    }

void infixToPrefix(char* infix, char* prefix) {
    char reversedInfix[MAX_SIZE];
    char tempPostfix[MAX_SIZE];
    int i = 0, j = 0;

    strcpy(reversedInfix, infix);
    reverseString(reversedInfix);

    swapParentheses(reversedInfix);

    top = -1;

    for (i = 0; reversedInfix[i] != '\0'; i++) {
        char ch = reversedInfix[i];

        if (isalnum(ch)) {
            tempPostfix[j++] = ch;
            }
        else if (ch == '(') {
            push(ch);
            }
        else if (ch == ')') {
            while (top != -1 && peek() != '(') {
                tempPostfix[j++] = pop();
                }
            pop();
            }
        else if (isOperator(ch)) {
            while (top != -1 && precedence(peek()) > precedence(ch)) {
                tempPostfix[j++] = pop();
                }
            push(ch);
            }
        }

    while (top != -1) {
        tempPostfix[j++] = pop();
        }
    tempPostfix[j] = '\0';

    strcpy(prefix, tempPostfix);
    reverseString(prefix);
    }

int main() {
    char infix[MAX_SIZE];
    char prefix[MAX_SIZE];

    printf("Enter an infix expression: ");
    scanf("%s", infix);

    infixToPrefix(infix, prefix);

    printf("Infix Expression: %s\n", infix);
    printf("Prefix Expression: %s\n", prefix);

    return 0;
    }