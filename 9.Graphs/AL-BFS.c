#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20

struct Node {
    int vertex;
    struct Node* next;
    };

struct Node* adjList[MAX_VERTICES];
int visited[MAX_VERTICES];
int queue[MAX_VERTICES];
int front = -1, rear = -1;
int numVertices;

void enqueue(int vertex) {
    if (rear == MAX_VERTICES - 1) {
        printf("Queue is full.\n");
        }
    else {
        if (front == -1) front = 0;
        rear++;
        queue[rear] = vertex;
        }
    }

int dequeue() {
    int item;
    if (front == -1 || front > rear) {
        printf("Queue is empty.\n");
        return -1;
        }
    else {
        item = queue[front];
        front++;
        if (front > rear) {
            front = -1;
            rear = -1;
            }
        return item;
        }
    }

int isQueueEmpty() {
    return front == -1;
    }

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

void bfs(int startVertex) {
    for (int i = 0; i < numVertices; i++) {
        visited[i] = 0;
        }

    visited[startVertex] = 1;
    enqueue(startVertex);

    printf("BFS Traversal: ");

    while (!isQueueEmpty()) {
        int currentVertex = dequeue();
        if (currentVertex == -1) break;

        printf("%d ", currentVertex);

        struct Node* temp = adjList[currentVertex];
        while (temp != NULL) {
            int neighbor = temp->vertex;
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                enqueue(neighbor);
                }
            temp = temp->next;
            }
        }
    printf("\n");
    }

int main() {
    numVertices = 5;
    int startVertex = 0;

    for (int i = 0; i < numVertices; i++) {
        adjList[i] = NULL;
        }

    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(1, 4);
    add_edge(2, 4);

    printf("Graph with %d vertices.\n", numVertices);
    printf("Starting BFS from vertex %d.\n", startVertex);
    bfs(startVertex);

    return 0;
    }