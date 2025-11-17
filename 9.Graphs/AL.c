#include <stdio.h>
#include <stdlib.h> // For malloc() and free()

typedef struct Node {
    int vertex;         // The destination vertex
    int weight;         // The weight of the edge
    struct Node* next;  // Pointer to the next node in the list
    } Node;

// The graph structure
typedef struct {
    int vertices;           // Number of vertices
    Node** adjLists; // An array of pointers to Node (one list per vertex)
    } Graph;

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

Graph* createGraph(int vertices) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (g == NULL) {
        printf("Error: Memory allocation failed for Graph.\n");
        exit(1);
        }
    g->vertices = vertices;

    // Allocate memory for the array of adjacency lists
    g->adjLists = (Node**)malloc(vertices * sizeof(Node*));
    if (g->adjLists == NULL) {
        printf("Error: Memory allocation failed for adjacency lists array.\n");
        exit(1);
        }

    // Initialize each adjacency list as empty (NULL)
    for (int i = 0; i < vertices; i++) {
        g->adjLists[i] = NULL;
        }

    return g;
    }

void addEdge(Graph* g, int src, int dest, int weight) {
    // Check if vertices are within bounds
    if (src >= g->vertices || dest >= g->vertices || src < 0 || dest < 0) {
        printf("Error: Invalid vertex index for edge (%d, %d).\n", src, dest);
        return;
        }

    // Add an edge from src to dest.
    // The new node is added to the beginning of src's list.
    // add to the start because 
    Node* newNodeDest = createNode(dest, weight);
    newNodeDest->next = g->adjLists[src];
    g->adjLists[src] = newNodeDest;

    // Since the graph is undirected, add an edge from dest to src as well.
    Node* newNodeSrc = createNode(src, weight);
    newNodeSrc->next = g->adjLists[dest];
    g->adjLists[dest] = newNodeSrc;
    }

void printGraph(Graph* g) {
    printf("Adjacency List:\n");
    for (int v = 0; v < g->vertices; v++) {
        Node* temp = g->adjLists[v];
        printf("Vertex %d: ", v);
        while (temp) {
            printf("-> %d (w: %d) ", temp->vertex, temp->weight);
            temp = temp->next;
            }
        printf("\n");
        }
    }

void freeGraph(Graph* g) {
    if (g == NULL) return;

    for (int i = 0; i < g->vertices; i++) {
        Node* current = g->adjLists[i];
        Node* next;
        while (current != NULL) {
            next = current->next; // Save next pointer
            free(current);        // Free current node
            current = next;       // Move to next node
            }
        }
    free(g->adjLists);
    free(g);
    }

int main() {
    int V = 5;
    Graph* g = createGraph(V);
    addEdge(g, 0, 1, 5);
    addEdge(g, 0, 4, 2);
    addEdge(g, 1, 3, 3);
    addEdge(g, 1, 4, 1);
    addEdge(g, 2, 4, 4);
    addEdge(g, 3, 4, 6);

    printGraph(g);

    freeGraph(g);
    return 0;
    }   