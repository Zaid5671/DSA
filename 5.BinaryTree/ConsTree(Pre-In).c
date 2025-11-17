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

int searchInorder(int in[], int start, int end, int data) {
    for (int i = start; i <= end; i++) {
        if (in[i] == data) {
            return i;
            }
        }
    return -1;
    }

struct Node* buildTree(int in[], int pre[], int inStart, int inEnd, int* preIndex) {
    if (inStart > inEnd) {
        return NULL;
        }

    int data = pre[*preIndex];
    (*preIndex)++;

    struct Node* node = createNode(data);

    if (inStart == inEnd) {
        return node;
        }

    int inIndex = searchInorder(in, inStart, inEnd, node->data);

    node->left = buildTree(in, pre, inStart, inIndex - 1, preIndex);
    node->right = buildTree(in, pre, inIndex + 1, inEnd, preIndex);

    return node;
    }

void postorderRecursive(struct Node* root) {
    if (root == NULL) {
        return;
        }
    postorderRecursive(root->left);
    postorderRecursive(root->right);
    printf("%d ", root->data);
    }

int main() {
    int in[] = { 4, 2, 5, 1, 6, 3 };
    int pre[] = { 1, 2, 4, 5, 3, 6 };
    int n = sizeof(in) / sizeof(in[0]);
    int preIndex = 0;

    printf("Building tree from:\n");
    printf("Inorder: ");
    for (int i = 0; i < n; i++) printf("%d ", in[i]);
    printf("\n");
    printf("Preorder: ");
    for (int i = 0; i < n; i++) printf("%d ", pre[i]);
    printf("\n");

    struct Node* root = buildTree(in, pre, 0, n - 1, &preIndex);

    printf("\n--- Postorder Traversal (Recursive) ---\n");
    postorderRecursive(root);
    printf("\n");

    return 0;
    }