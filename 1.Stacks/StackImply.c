#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Stack {
    int top;
    unsigned capacity;
    int* array;
    };

struct Stack* createStack(unsigned capacity) {
    struct Stack* stack = (struct Stack*)malloc(sizeof(struct Stack));
    if (!stack) return NULL;
    stack->capacity = capacity;
    stack->top = -1;
    stack->array = (int*)malloc(stack->capacity * sizeof(int));
    if (!stack->array) { free(stack);return NULL; }
    return stack;
    }

int isEmpty(struct Stack* stack) {
    return stack->top == -1;
    }

int isFull(struct Stack* stack) {
    return stack->top == stack->capacity - 1;
    }

void push(struct Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow! Expression too large.\n");
        exit(1);
        }
    stack->array[++stack->top] = item;
    }

int pop(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow! Invalid expression.\n");
        exit(1);
        }
    return stack->array[stack->top--];
    }

int evaluatePostfix(char* exp, int* nums) {
    struct Stack* stack = createStack(100);
    if (!stack) {
        printf("Stack creation failed!\n");
        return -1;
        }

    for (int i = 0; exp[i] != '\0'; i++) {
        char ch = exp[i];

        if (ch >= 'a' && ch <= 'z') {
            push(stack, nums[ch - 'a']);
            }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            int val2 = pop(stack);
            int val1 = pop(stack);

            switch (ch) {
                    case '+': push(stack, val1 + val2); break;
                    case '-': push(stack, val1 - val2); break;
                    case '*': push(stack, val1 * val2); break;
                    case '/':
                        if (val2 == 0) {
                            printf("Division by zero error!\n");
                            free(stack->array);
                            free(stack);
                            exit(1);
                            }
                        push(stack, val1 / val2);
                        break;
                }
            }
        else {
            printf("Invalid character in expression: %c\n", ch);
            free(stack->array);
            free(stack);
            exit(1);
            }
        }

    int result = pop(stack);
    if (!isEmpty(stack)) {
        printf("Invalid postfix expression!\n");
        free(stack->array);
        free(stack);
        exit(1);
        }

    free(stack->array);
    free(stack);
    return result;
    }


int main() {
    char exp[100];
    int nums[26] = { 0 };

    printf("Enter a postfix expression (only lowercase vars and + - * /): ");
    scanf("%s", exp);

    int n;
    printf("How many variables in the expression? ");
    scanf("%d", &n);

    printf("Enter values for variables (e.g., a 5):\n");
    char var;
    int val;
    for (int i = 0; i < n; i++) {
        scanf(" %c %d", &var, &val);
        nums[var - 'a'] = val;
        }

    int result = evaluatePostfix(exp, nums);
    printf("Result: %d\n", result);

    return 0;
    }
