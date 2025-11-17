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

void displayInorder(struct Node* root) {
    if (root == NULL) return;
    displayInorder(root->left);
    printf("%d ", root->data);
    displayInorder(root->right);
    }

int areEqual(struct Node* root1, struct Node* root2) {
    if (root1 == NULL && root2 == NULL) {
        return 1;
        }

    if (root1 == NULL || root2 == NULL) {
        return 0;
        }

    if (root1->data != root2->data) {
        return 0;
        }

    return areEqual(root1->left, root2->left) && areEqual(root1->right, root2->right);
    }

struct Node* mirrorTree(struct Node* root) {
    if (root == NULL) {
        return NULL;
        }

    mirrorTree(root->left);
    mirrorTree(root->right);

    struct Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    return root;
    }

int main() {
    struct Node* root1 = createNode(10);
    root1->left = createNode(5);
    root1->right = createNode(15);
    root1->left->left = createNode(3);

    struct Node* root2 = createNode(10);
    root2->left = createNode(5);
    root2->right = createNode(15);
    root2->left->left = createNode(3);

    struct Node* root3 = createNode(10);
    root3->left = createNode(5);
    root3->right = createNode(20);

    printf("--- Tree Equality Check ---\n");
    if (areEqual(root1, root2)) {
        printf("Tree 1 and Tree 2 are equal.\n");
        }
    else {
        printf("Tree 1 and Tree 2 are NOT equal.\n");
        }

    if (areEqual(root1, root3)) {
        printf("Tree 1 and Tree 3 are equal.\n");
        }
    else {
        printf("Tree 1 and Tree 3 are NOT equal.\n");
        }

    printf("\n--- Tree Mirror ---\n");
    printf("Original Tree 1 Inorder: ");
    displayInorder(root1);
    printf("\n");

    mirrorTree(root1);

    printf("Mirrored Tree 1 Inorder: ");
    displayInorder(root1);
    printf("\n");

    return 0;
    }