#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* left, * right;
    };

void printInorder(struct node* node) {
    if (node == NULL) return;
    printInorder(node->left);
    printf("%d ", node->data);
    printInorder(node->right);
    }

struct node* create() {
    struct node* temp;
    int data, choice;

    printf("\nPress 0 to exit, 1 for new node: ");
    if (scanf("%d", &choice) != 1) return NULL;

    if (choice == 0) {
        return NULL;
        }
    else {
        temp = (struct node*)malloc(sizeof(struct node));
        if (temp == NULL) {
            fprintf(stderr, "Memory allocation failed!\n");
            return NULL;
            }

        printf("Enter the data: ");
        if (scanf("%d", &data) != 1) data = 0;
        temp->data = data;

        printf("\nEnter the left child of %d\n", data);
        temp->left = create();

        printf("\nEnter the right child of %d\n", data);
        temp->right = create();

        return temp;
        }
    }

void freeTree(struct node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
    }

// Helper for left view: level starts at 1, maxLevel is pointer to int
void leftViewUtil(struct node* root, int level, int* maxLevel) {
    if (root == NULL) return;

    //If this is the first node of its level 
    if (*maxLevel < level) {
        printf("%d ", root->data);
        *maxLevel = level;
        }

    //Recur for left first, then right 
    leftViewUtil(root->left, level + 1, maxLevel);
    leftViewUtil(root->right, level + 1, maxLevel);
    }


void leftView(struct node* root) {
    int maxLevel = 0;
    printf("Left side view: ");
    leftViewUtil(root, 1, &maxLevel);
    printf("\n");
    }

int main() {
    struct node* root;
    printf("Creating tree\n");
    root = create();

    printf("\nInorder traversal of binary tree is:\n");
    printInorder(root);
    printf("\n");

    leftView(root);

    freeTree(root);
    return 0;
    }
