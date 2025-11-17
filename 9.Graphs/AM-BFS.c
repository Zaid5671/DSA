#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20

int graph[MAX_VERTICES][MAX_VERTICES];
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

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
    }

void bfs(int startVertex) {
    int i;
    for (i = 0; i < numVertices; i++) {
        visited[i] = 0;
        }

    visited[startVertex] = 1;
    enqueue(startVertex);

    printf("BFS Traversal: ");

    while (!isQueueEmpty()) {
        int currentVertex = dequeue();
        if (currentVertex == -1) break;

        printf("%d ", currentVertex);

        for (i = 0; i < numVertices; i++) {
            if (graph[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                enqueue(i);
                }
            }
        }
    printf("\n");
    }

int main() {
    numVertices = 5;
    int startVertex = 0;

    for (int i = 0; i < numVertices; i++) {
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
    printf("Starting BFS from vertex %d.\n", startVertex);
    bfs(startVertex);

    return 0;
    }