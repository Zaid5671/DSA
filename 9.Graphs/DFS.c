// on Adjacency List

/**
 * C implementation of Depth First Search (DFS)
 * using an Adjacency List (weighted, undirected graph).
 *
 * This implementation uses recursion.
 * Note: The weights are stored but not used by this traversal.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> // For true/false

 // --- Graph Structure (from previous example) ---

 // A node in the adjacency list
typedef struct Node {
    int vertex;
    int weight;
    struct Node* next;
    } Node;

// The graph structure
typedef struct {
    int vertices;
    Node** adjLists;
    } Graph;

// Function to create a new adjacency list node
Node* createNode(int v, int w) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed for Node.\n");
        exit(1);
        }
    newNode->vertex = v;
    newNode->weight = w;
    newNode->next = NULL;
    return newNode;
    }

// Function to create and initialize a graph
Graph* createGraph(int vertices) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (g == NULL) {
        printf("Error: Memory allocation failed for Graph.\n");
        exit(1);
        }
    g->vertices = vertices;
    g->adjLists = (Node**)malloc(vertices * sizeof(Node*));
    if (g->adjLists == NULL) {
        printf("Error: Memory allocation failed for adjacency lists array.\n");
        exit(1);
        }
    for (int i = 0; i < vertices; i++) {
        g->adjLists[i] = NULL;
        }
    return g;
    }

// Function to add an edge
void addEdge(Graph* g, int src, int dest, int weight) {
    if (src >= g->vertices || dest >= g->vertices || src < 0 || dest < 0) return;
    Node* newNodeDest = createNode(dest, weight);
    newNodeDest->next = g->adjLists[src];
    g->adjLists[src] = newNodeDest;
    Node* newNodeSrc = createNode(src, weight);
    newNodeSrc->next = g->adjLists[dest];
    g->adjLists[dest] = newNodeSrc;
    }

// Function to free the graph memory
void freeGraph(Graph* g) {
    if (g == NULL) return;
    for (int i = 0; i < g->vertices; i++) {
        Node* current = g->adjLists[i];
        Node* next;
        while (current != NULL) {
            next = current->next;
            free(current);
            current = next;
            }
        }
    free(g->adjLists);
    free(g);
    }

// --- DFS Algorithm ---

/**
 * @brief Recursive helper function for DFS.
 * @param g The graph.
 * @param v The current vertex.
 * @param visited An array to keep track of visited vertices.
 */
void DFS(Graph* g, int v, bool* visited) {
    // Mark the current vertex as visited and print it
    visited[v] = true;
    printf("Visited %d\n", v);

    // Recur for all adjacent vertices
    Node* temp = g->adjLists[v];
    while (temp != NULL) {
        int adjVertex = temp->vertex;
        if (!visited[adjVertex]) {
            printf("  -> Going from %d to %d\n", v, adjVertex);
            // Recursive call
            DFS(g, adjVertex, visited);
            }
        temp = temp->next;
        }
    printf("<- Backtracking from %d\n", v);
    }

/**
 * @brief Main DFS traversal function to handle disconnected graphs.
 * @param g The graph.
 */
void DFSTraversal(Graph* g) {
    // Create a visited array, initialized to false
    bool* visited = (bool*)calloc(g->vertices, sizeof(bool));

    printf("Depth First Search (DFS) Traversal:\n");

    // Loop through all vertices in case the graph is disconnected
    for (int i = 0; i < g->vertices; i++) {
        if (!visited[i]) {
            printf("\nStarting component from vertex %d:\n", i);
            // Call DFS for the component starting at vertex 'i'
            DFS(g, i, visited);
            }
        }

    // Clean up
    free(visited);
    printf("\nDFS Traversal Complete.\n");
    }


// --- Main Function ---
int main() {
    int V = 5;
    Graph* g = createGraph(V);

    // Add the same weighted edges as before
    addEdge(g, 0, 1, 5);
    addEdge(g, 0, 4, 2);
    addEdge(g, 1, 3, 3);
    addEdge(g, 1, 4, 1);
    addEdge(g, 2, 4, 4);
    addEdge(g, 3, 4, 6);

    // Perform DFS Traversal
    DFSTraversal(g);

    // Clean up memory
    freeGraph(g);

    return 0;
    }