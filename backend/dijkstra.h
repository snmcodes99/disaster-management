#ifndef DIJKSTRA_H
#define DIJKSTRA_H

// Priority queue node for Dijkstra
typedef struct PQNode {
    int city_id;
    int distance;
    struct PQNode* next;
} PQNode;

// Priority queue structure
typedef struct PriorityQueue {
    PQNode* head;
} PriorityQueue;

// Path result structure
typedef struct PathResult {
    int* path;
    int path_length;
    int total_distance;
} PathResult;

// Function declarations
PriorityQueue* create_pq();
void pq_push(PriorityQueue* pq, int city_id, int distance);
PQNode* pq_pop(PriorityQueue* pq);
int pq_is_empty(PriorityQueue* pq);
void free_pq(PriorityQueue* pq);

PathResult* dijkstra(int src, int dest);
void free_path_result(PathResult* result);

#endif