#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    };

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
    }

int countTotalNodes(struct Node* root) {
    if (root == NULL) {
        return 0;
        }
    return 1 + countTotalNodes(root->left) + countTotalNodes(root->right);
    }

int countTerminalNodes(struct Node* root) {
    if (root == NULL) {
        return 0;
        }
    if (root->left == NULL && root->right == NULL) {
        return 1;
        }
    return countTerminalNodes(root->left) + countTerminalNodes(root->right);
    }

int countNonTerminalNodes(struct Node* root) {
    if (root == NULL) {
        return 0;
        }
    if (root->left == NULL && root->right == NULL) {
        return 0;
        }
    return 1 + countNonTerminalNodes(root->left) + countNonTerminalNodes(root->right);
    }

int main() {
    struct Node* root = createNode(10);
    root->left = createNode(5);
    root->right = createNode(15);
    root->left->left = createNode(3);
    root->left->right = createNode(7);
    root->right->right = createNode(20);

    printf("--- Node Counts ---\n");

    int total = countTotalNodes(root);
    printf("Total Nodes: %d\n", total);

    int terminal = countTerminalNodes(root);
    printf("Terminal Nodes (Leaves): %d\n", terminal);

    int nonTerminal = countNonTerminalNodes(root);
    printf("Non-Terminal Nodes: %d\n", nonTerminal);

    return 0;
    }