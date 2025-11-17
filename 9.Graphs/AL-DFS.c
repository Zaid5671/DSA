#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20

struct Node {
    int vertex;
    struct Node* next;
    };

struct Node* adjList[MAX_VERTICES];
int visited[MAX_VERTICES];
int numVertices;

struct Node* createNode(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
    }

void add_edge(int u, int v) {
    struct Node* newNodeV = createNode(v);
    newNodeV->next = adjList[u];
    adjList[u] = newNodeV;

    struct Node* newNodeU = createNode(u);
    newNodeU->next = adjList[v];
    adjList[v] = newNodeU;
    }

void dfs(int vertex) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    struct Node* temp = adjList[vertex];
    while (temp != NULL) {
        int neighbor = temp->vertex;
        if (!visited[neighbor]) {
            dfs(neighbor);
            }
        temp = temp->next;
        }
    }

int main() {
    numVertices = 5;
    int startVertex = 0;

    for (int i = 0; i < numVertices; i++) {
        adjList[i] = NULL;
        visited[i] = 0;
        }

    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(1, 4);
    add_edge(2, 4);

    printf("Graph with %d vertices.\n", numVertices);
    printf("Starting DFS from vertex %d.\n", startVertex);

    printf("DFS Traversal: ");
    dfs(startVertex);
    printf("\n");

    return 0;
    }