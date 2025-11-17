#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define NUM_STACKS 4

int array[MAX_SIZE];

int top[NUM_STACKS];
int base[NUM_STACKS];

void initializeStacks() {
    int stackSize = MAX_SIZE / NUM_STACKS;

    printf("Initializing %d stacks with partition size %d...\n", NUM_STACKS, stackSize);
    for (int i = 0; i < NUM_STACKS; i++) {
        base[i] = i * stackSize;
        top[i] = base[i] - 1;
        printf("Stack %d: Base = %d, Initial Top = %d\n", i, base[i], top[i]);
        }
    }

void push(int stackNum, int item) {
    if (stackNum < 0 || stackNum >= NUM_STACKS) {
        printf("Error: Invalid stack number %d.\n", stackNum);
        return;
        }

    int limit = (stackNum == NUM_STACKS - 1) ? (MAX_SIZE - 1) : (base[stackNum + 1] - 1);

    if (top[stackNum] >= limit) {
        printf("Stack Overflow on Stack %d!\n", stackNum);
        }
    else {
        top[stackNum]++;
        array[top[stackNum]] = item;
        printf("Pushed %d onto Stack %d (Index: %d)\n", item, stackNum, top[stackNum]);
        }
    }

int pop(int stackNum) {
    if (stackNum < 0 || stackNum >= NUM_STACKS) {
        printf("Error: Invalid stack number %d.\n", stackNum);
        return -1;
        }

    if (top[stackNum] < base[stackNum]) {
        printf("Stack Underflow on Stack %d!\n", stackNum);
        return -1;
        }
    else {
        int item = array[top[stackNum]];
        top[stackNum]--;
        printf("Popped %d from Stack %d (New Top Index: %d)\n", item, stackNum, top[stackNum]);
        return item;
        }
    }

void peek(int stackNum) {
    if (stackNum < 0 || stackNum >= NUM_STACKS) {
        printf("Error: Invalid stack number %d.\n", stackNum);
        return;
        }

    if (top[stackNum] < base[stackNum]) {
        printf("Stack %d is empty.\n", stackNum);
        }
    else {
        printf("Top of Stack %d is %d (Index: %d)\n", stackNum, array[top[stackNum]], top[stackNum]);
        }
    }

int main() {
    initializeStacks();

    printf("\n--- Pushing elements ---\n");
    push(0, 10);
    push(0, 20);

    push(2, 100);
    push(2, 200);
    push(2, 300);

    push(3, 999);

    push(1, 55);

    printf("\n--- Peeking elements ---\n");
    peek(0);
    peek(1);
    peek(2);
    peek(3);

    printf("\n--- Popping elements ---\n");
    pop(2);

    pop(0);
    pop(0);

    pop(0);

    printf("\n--- Testing Overflow (Stack 2) ---\n");
    int stack2_size = (MAX_SIZE / NUM_STACKS);
    push(2, 400);
    push(2, 500);
    for (int i = 0; i < stack2_size - 4; i++) {
        push(2, 600 + i);
        }
    peek(2);
    push(2, 9999);


    return 0;
    }