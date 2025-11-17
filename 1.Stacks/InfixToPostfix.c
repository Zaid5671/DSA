#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
typedef struct Stack {
    int top;
    char* arr;
    int capacity;
    } Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->capacity = capacity;
    stack->top = -1;
    stack->arr = (char*)malloc(capacity * sizeof(char));
    return stack;
    }

int isFull(Stack* stack) {
    return stack->top == stack->capacity - 1;
    }

int isEmpty(Stack* stack) {
    return stack->top == -1;
    }

void push(Stack* stack, char value) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
        return;
        }
    stack->arr[++stack->top] = value;
    }

char top(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
        }
    return stack->arr[stack->top];
    }

char pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
        }
    return stack->arr[stack->top--];
    }

char peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
        }
    return stack->arr[stack->top];
    }

void freeStack(Stack* stack) {
    free(stack->arr);
    free(stack);
    }

int getPrecedence(char op) {
    switch (op) {
            case '+':
            case '-':
                return 1;
            case '*':
            case '/':
                return 2;
            case '^':
                return 3;
            default:
                return 0;
        }
    }
char* infixToPostfix(char* exp) {
    int n = (int)strlen(exp);
    Stack* stack = createStack(n); // enough to hold all operators + parentheses
    if (!stack) {
        return NULL;
        }

    char* ans = (char*)malloc(n + 1); // result length at most n
    if (!ans) {
        freeStack(stack);
        return NULL;
        }

    int j = 0; // index for ans
    for (int i = 0; i < n; i++) {
        char ch = exp[i];

        if (ch == ' ' || ch == '\t')
            continue; // skip whitespace if any

        // Operand: letter or digit
        // is alpha checks for alphabetic characters (a-z, A-Z)
        // is digit checks for numeric characters (0-9)
        if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch)) {
            ans[j++] = ch;
            }
        else if (ch == '(') {
            push(stack, ch);
            }
        else if (ch == ')') {
            // Pop until '('
            while (!isEmpty(stack) && peek(stack) != '(') {
                ans[j++] = pop(stack);
                }
            if (!isEmpty(stack) && peek(stack) == '(') {
                pop(stack); // discard '('
                }
            else {
                printf("Error: Mismatched parentheses.\n");
                free(ans);
                freeStack(stack);
                return NULL;
                }
            }
        else { // Operator
            int currPrec = getPrecedence(ch);
            if (currPrec == 0) {
                printf("Error: Invalid character '%c' in expression.\n", ch);
                free(ans);
                freeStack(stack);
                return NULL;
                }
            // For left-associative operators (+,-,*,/,%,) pop while precedence >= current
            // For right-associative (^) pop while precedence > current
            while (!isEmpty(stack)) {
                char topOp = peek(stack);
                if (topOp == '(')
                    break;
                int topPrec = getPrecedence(topOp);
                if (topPrec >= currPrec) {
                    ans[j++] = pop(stack);
                    }
                else {
                    break;
                    }
                }
            push(stack, ch);
            }
        }

    // Pop remaining operators
    while (!isEmpty(stack)) {
        char op = pop(stack);
        if (op == '(' || op == ')') {
            printf("Error: Mismatched parentheses.\n");
            free(ans);
            freeStack(stack);
            return NULL;
            }
        ans[j++] = op;
        }
    ans[j] = '\0';
    freeStack(stack);
    return ans;
    }
int main() {
    char exp[100];
    printf("Enter an infix expression (only lowercase vars and + - * /): ");
    scanf("%s", exp);
    char* postfix = infixToPostfix(exp);
    printf("Postfix expression: %s\n", postfix);
    free(postfix);
    return 0;
    }