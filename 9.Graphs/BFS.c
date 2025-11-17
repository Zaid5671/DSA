//On Adjecency List 
/**
 * C implementation of Breadth First Search (BFS)
 * using an Adjacency List (weighted, undirected graph).
 *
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

// --- Queue Implementation for BFS ---

// A simple queue structure
typedef struct {
    int* items;     // Array to store queue elements
    int front;      // Front index
    int rear;       // Rear index
    int capacity;   // Max capacity
    } Queue;

// Create a new queue
Queue* createQueue(int capacity) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->items = (int*)malloc(capacity * sizeof(int));
    q->capacity = capacity;
    q->front = -1;
    q->rear = -1;
    return q;
    }

// Check if the queue is empty
bool isEmpty(Queue* q) {
    return q->front == -1;
    }

// Add an element to the queue
void enqueue(Queue* q, int value) {
    if (q->rear == q->capacity - 1) {
        printf("Queue is full!\n");
        }
    else {
        if (q->front == -1) {
            q->front = 0;
            }
        q->rear++;
        q->items[q->rear] = value;
        }
    }

// Remove an element from the queue
int dequeue(Queue* q) {
    int item;
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        item = -1;
        }
    else {
        item = q->items[q->front];
        q->front++;
        if (q->front > q->rear) {
            // Reset queue when it becomes empty
            q->front = q->rear = -1;
            }
        }
    return item;
    }

// Free the queue memory
void freeQueue(Queue* q) {
    free(q->items);
    free(q);
    }

// --- BFS Algorithm ---

/**
 * @brief Performs BFS traversal starting from a given vertex.
 * @param g The graph.
 * @param startVertex The vertex to start the traversal from.
 * @param visited An array to keep track of visited vertices.
 * @param q The queue for BFS.
 */
void BFS(Graph* g, int startVertex, bool* visited, Queue* q) {
    // Mark the current vertex as visited and enqueue it
    visited[startVertex] = true;
    enqueue(q, startVertex);
    printf("Visited %d (start)\n", startVertex);

    while (!isEmpty(q)) {
        // Dequeue a vertex and print it
        int currentVertex = dequeue(q);
        printf("Processing vertex %d\n", currentVertex);

        // Get all adjacent vertices of the dequeued vertex
        Node* temp = g->adjLists[currentVertex];

        while (temp) {
            int adjVertex = temp->vertex;

            // If the adjacent vertex has not been visited,
            // mark it visited and enqueue it
            if (!visited[adjVertex]) {
                visited[adjVertex] = true;
                enqueue(q, adjVertex);
                printf("  -> Enqueued %d (from %d)\n", adjVertex, currentVertex);
                }
            temp = temp->next;
            }
        }
    }

/**
 * @brief Main BFS traversal function to handle disconnected graphs.
 * @param g The graph.
 */
void BFSTraversal(Graph* g) {
    // Create a visited array, initialized to false
    bool* visited = (bool*)calloc(g->vertices, sizeof(bool));
    Queue* q = createQueue(g->vertices);

    printf("Breadth First Search (BFS) Traversal:\n");

    // Loop through all vertices in case the graph is disconnected
    for (int i = 0; i < g->vertices; i++) {
        if (!visited[i]) {
            printf("\nStarting component from vertex %d:\n", i);
            // Call BFS for the component starting at vertex 'i'
            BFS(g, i, visited, q);
            }
        }

    // Clean up
    free(visited);
    freeQueue(q);
    printf("\nBFS Traversal Complete.\n");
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

    // Perform BFS Traversal
    BFSTraversal(g);

    // Clean up memory
    freeGraph(g);

    return 0;
    }