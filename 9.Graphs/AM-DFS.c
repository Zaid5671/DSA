#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20

int graph[MAX_VERTICES][MAX_VERTICES];
int visited[MAX_VERTICES];
int numVertices;

void dfs(int vertex) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    for (int i = 0; i < numVertices; i++) {
        if (graph[vertex][i] == 1 && !visited[i]) {
            dfs(i);
            }
        }
    }

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
    }

int main() {
    numVertices = 5;
    int startVertex = 0;

    for (int i = 0; i < numVertices; i++) {
        visited[i] = 0;
        for (int j = 0; j < numVertices; j++) {
            graph[i][j] = 0;
            }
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