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

struct Node* createRecursive() {
    int data;
    printf("Enter data (-1 for no node): ");
    scanf("%d", &data);

    if (data == -1) {
        return NULL;
        }

    struct Node* newNode = createNode(data);

    printf("Enter left child for %d:\n", data);
    newNode->left = createRecursive();

    printf("Enter right child for %d:\n", data);
    newNode->right = createRecursive();

    return newNode;
    }

void inorderRecursive(struct Node* root) {
    if (root == NULL) {
        return;
        }
    inorderRecursive(root->left);
    printf("%d ", root->data);
    inorderRecursive(root->right);
    }

int height(struct Node* root) {
    if (root == NULL) {
        return -1;
        }
    else {
        int leftHeight = height(root->left);
        int rightHeight = height(root->right);

        if (leftHeight > rightHeight) {
            return (leftHeight + 1);
            }
        else {
            return (rightHeight + 1);
            }
        }
    }

int main() {
    struct Node* root = NULL;

    printf("--- Create Binary Tree ---\n");
    root = createRecursive();

    printf("\n--- InOrder Traversal ---\n");
    inorderRecursive(root);
    printf("\n");

    printf("\n--- Height of the Tree ---\n");
    int treeHeight = height(root);
    printf("Height: %d\n", treeHeight);

    return 0;
    }