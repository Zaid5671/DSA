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

struct Node* insertBST(struct Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
        }
    if (data < root->data) {
        root->left = insertBST(root->left, data);
        }
    else if (data > root->data) {
        root->right = insertBST(root->right, data);
        }
    return root;
    }

void printDescending(struct Node* root) {
    if (root == NULL) {
        return;
        }
    printDescending(root->right);
    printf("%d ", root->data);
    printDescending(root->left);
    }

int main() {
    struct Node* root = NULL;

    root = insertBST(root, 50);
    insertBST(root, 30);
    insertBST(root, 70);
    insertBST(root, 20);
    insertBST(root, 40);
    insertBST(root, 60);
    insertBST(root, 80);

    printf("--- BST in Descending Order ---\n");
    printDescending(root);
    printf("\n");

    return 0;
    }