#include <stdio.h>
#include <stdlib.h> // For exit()
#define MAX_VERTICES 50

typedef struct {
    int vertices; // Number of vertices in the graph
    int matrix[MAX_VERTICES][MAX_VERTICES]; // The adjacency matrix
    } Graph;

void initializeGraph(Graph* g, int vertices) {
    if (vertices > MAX_VERTICES) {
        printf("Error: Number of vertices exceeds maximum allowed (%d).\n", MAX_VERTICES);
        exit(1);
        }

    g->vertices = vertices;

    // Initialize the matrix to all 0s (no edges)
    // (Assuming 0 represents no edge and weights are positive)
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matrix[i][j] = 0;
            }
        }
    }

void addEdge(Graph* g, int src, int dest, int weight) {
    // Check if vertices are within bounds
    if (src >= g->vertices || dest >= g->vertices || src < 0 || dest < 0) {
        printf("Error: Invalid vertex index for edge (%d, %d).\n", src, dest);
        return;
        }

    // Add the edge with its weight
    g->matrix[src][dest] = weight;
    // Since it's an undirected graph, add the reverse edge
    g->matrix[dest][src] = weight;
    }

void printGraph(Graph* g) {
    printf("Adjacency Matrix:\n");
    printf("  ");
    // Print column headers
    for (int i = 0; i < g->vertices; i++) {
        printf("%d ", i);
        }
    printf("\n");
    printf("--");
    for (int i = 0; i < g->vertices; i++) {
        printf("--");
        }
    printf("\n");

    // Print rows
    for (int i = 0; i < g->vertices; i++) {
        printf("%d| ", i); // Print row header
        for (int j = 0; j < g->vertices; j++) {
            printf("%d ", g->matrix[i][j]);
            }
        printf("\n");
        }
    }

int main() {
    int V = 5;
    Graph g;

    initializeGraph(&g, V);
    addEdge(&g, 0, 1, 5);
    addEdge(&g, 0, 4, 2);
    addEdge(&g, 1, 3, 3);
    addEdge(&g, 1, 4, 1);
    addEdge(&g, 2, 4, 4);
    addEdge(&g, 3, 4, 6);

    printGraph(&g);
    }
