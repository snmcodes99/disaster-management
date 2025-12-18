#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "dijkstra.h"
#include "graph.h"

PriorityQueue* create_pq() {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->head = NULL;
    return pq;
}

void pq_push(PriorityQueue* pq, int city_id, int distance) {
    PQNode* new_node = (PQNode*)malloc(sizeof(PQNode));
    new_node->city_id = city_id;
    new_node->distance = distance;
    new_node->next = NULL;

    if (pq->head == NULL || distance < pq->head->distance) {
        new_node->next = pq->head;
        pq->head = new_node;
    } else {
        PQNode* curr = pq->head;
        while (curr->next != NULL && curr->next->distance <= distance) {
            curr = curr->next;
        }
        new_node->next = curr->next;
        curr->next = new_node;
    }
}

PQNode* pq_pop(PriorityQueue* pq) {
    if (pq->head == NULL) return NULL;
    PQNode* node = pq->head;
    pq->head = pq->head->next;
    return node;
}

int pq_is_empty(PriorityQueue* pq) {
    return pq->head == NULL;
}

void free_pq(PriorityQueue* pq) {
    while (pq->head != NULL) {
        PQNode* temp = pq->head;
        pq->head = pq->head->next;
        free(temp);
    }
    free(pq);
}

PathResult* dijkstra(int src, int dest) {
    if (g_graph == NULL || g_graph->city_count == 0) {
        return NULL;
    }

    int n = g_graph->city_count;
    int* dist = (int*)malloc(n * sizeof(int));
    int* parent = (int*)malloc(n * sizeof(int));
    int* visited = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[src] = 0;

    PriorityQueue* pq = create_pq();
    pq_push(pq, src, 0);

    while (!pq_is_empty(pq)) {
        PQNode* node = pq_pop(pq);
        int u = node->city_id;
        int u_dist = node->distance;
        free(node);

        if (visited[u]) continue;
        visited[u] = 1;

        if (u == dest) break;

        Edge* edge = get_edges(u);
        while (edge != NULL) {
            int v = edge->dest_id;
            int weight = edge->distance;

            if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq_push(pq, v, dist[v]);
            }
            edge = edge->next;
        }
    }

    free_pq(pq);

    PathResult* result = (PathResult*)malloc(sizeof(PathResult));
    
    if (dist[dest] == INT_MAX) {
        result->path = NULL;
        result->path_length = 0;
        result->total_distance = -1;
    } else {
        // Reconstruct path
        int count = 0;
        int curr = dest;
        while (curr != -1) {
            count++;
            curr = parent[curr];
        }

        result->path = (int*)malloc(count * sizeof(int));
        result->path_length = count;
        result->total_distance = dist[dest];

        curr = dest;
        for (int i = count - 1; i >= 0; i--) {
            result->path[i] = curr;
            curr = parent[curr];
        }
    }

    free(dist);
    free(parent);
    free(visited);

    return result;
}

void free_path_result(PathResult* result) {
    if (result != NULL) {
        if (result->path != NULL) {
            free(result->path);
        }
        free(result);
    }
}