#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_NODES 1000
#define NUM_THREADS 4

// Node structure for adjacency list
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// Graph structure
typedef struct {
    int num_vertices;
    Node* adj_list[MAX_NODES];
} Graph;

// Queue structure for BFS
typedef struct {
    int items[MAX_NODES];
    int front, rear;
} Queue;

// Shared data
Graph graph;
Queue queue;
bool visited[MAX_NODES];
pthread_mutex_t queue_mutex;
pthread_barrier_t barrier;

// Function to create a new node
Node* createNode(int vertex) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = vertex;
    newNode->next = NULL;
    return newNode;
}

// Function to initialize the graph
void initGraph(Graph* g, int vertices) {
    g->num_vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->adj_list[i] = NULL;
    }
}

// Function to add an edge to the graph (Undirected)
void addEdge(Graph* g, int src, int dest) {
    Node* newNode = createNode(dest);
    newNode->next = g->adj_list[src];
    g->adj_list[src] = newNode;

    newNode = createNode(src);
    newNode->next = g->adj_list[dest];
    g->adj_list[dest] = newNode;
}

// Queue functions
void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

void enqueue(Queue* q, int value) {
    q->items[q->rear++] = value;
}

int dequeue(Queue* q) {
    if (q->front == q->rear) return -1; // Empty queue
    return q->items[q->front++];
}

// Parallel BFS function
void* parallelBFS(void* arg) {
    while (1) {
        pthread_mutex_lock(&queue_mutex);
        int node = dequeue(&queue);
        pthread_mutex_unlock(&queue_mutex);

        if (node == -1) break; // Queue is empty

        printf("Thread %ld visiting node %d\n", pthread_self(), node);

        Node* temp = graph.adj_list[node];
        while (temp) {
            int adjNode = temp->vertex;

            pthread_mutex_lock(&queue_mutex);
            if (!visited[adjNode]) {
                visited[adjNode] = true;
                enqueue(&queue, adjNode);
            }
            pthread_mutex_unlock(&queue_mutex);

            temp = temp->next;
        }

        pthread_barrier_wait(&barrier);
    }
    pthread_exit(NULL);
}

// Main function
int main() {
    int vertices = 8;
    initGraph(&graph, vertices);
    initQueue(&queue);
    pthread_mutex_init(&queue_mutex, NULL);
    pthread_barrier_init(&barrier, NULL, NUM_THREADS);

    // Creating a sample graph
    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 3);
    addEdge(&graph, 1, 4);
    addEdge(&graph, 2, 5);
    addEdge(&graph, 2, 6);
    addEdge(&graph, 3, 7);

    // Mark all nodes as unvisited
    for (int i = 0; i < vertices; i++) visited[i] = false;

    // Start BFS from node 0
    visited[0] = true;
    enqueue(&queue, 0);

    pthread_t threads[NUM_THREADS];

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, parallelBFS, NULL);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&queue_mutex);
    pthread_barrier_destroy(&barrier);

    return 0;
}

