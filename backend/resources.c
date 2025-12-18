#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "resources.h"
#include "graph.h"
#include "dijkstra.h"

RequestQueue* g_request_queue = NULL;
static int next_request_id = 1;

void init_request_queue() {
    if (g_request_queue == NULL) {
        g_request_queue = (RequestQueue*)malloc(sizeof(RequestQueue));
        g_request_queue->head = NULL;
        g_request_queue->count = 0;
    }
}

int add_disaster_request(int city_id, int priority, int required_resources) {
    DisasterRequest* new_req = (DisasterRequest*)malloc(sizeof(DisasterRequest));
    new_req->id = next_request_id++;
    new_req->city_id = city_id;
    new_req->priority = priority;
    new_req->required_resources = required_resources;
    strcpy(new_req->status, "pending");
    new_req->next = NULL;

    // Insert by priority (higher priority first)
    if (g_request_queue->head == NULL || priority > g_request_queue->head->priority) {
        new_req->next = g_request_queue->head;
        g_request_queue->head = new_req;
    } else {
        DisasterRequest* curr = g_request_queue->head;
        while (curr->next != NULL && curr->next->priority >= priority) {
            curr = curr->next;
        }
        new_req->next = curr->next;
        curr->next = new_req;
    }

    g_request_queue->count++;
    return new_req->id;
}

void process_allocations(AllocationResult** results, int* result_count) {
    *result_count = 0;
    *results = NULL;

    if (g_request_queue->head == NULL) {
        return;
    }

    // Count pending requests
    int pending = 0;
    DisasterRequest* curr = g_request_queue->head;
    while (curr != NULL) {
        if (strcmp(curr->status, "pending") == 0) {
            pending++;
        }
        curr = curr->next;
    }

    if (pending == 0) return;

    *results = (AllocationResult*)malloc(pending * sizeof(AllocationResult));

    curr = g_request_queue->head;
    while (curr != NULL) {
        if (strcmp(curr->status, "pending") == 0) {
            City* affected = find_city_by_id(curr->city_id);
            
            // Find nearest city with sufficient resources
            int best_support_id = -1;
            int best_distance = INT_MAX;

            City* potential = g_graph->cities;
            while (potential != NULL) {
                if (potential->id != curr->city_id && 
                    potential->resources >= curr->required_resources &&
                    potential->damage_level < 5) {
                    
                    PathResult* path = dijkstra(curr->city_id, potential->id);
                    if (path != NULL && path->total_distance >= 0 && 
                        path->total_distance < best_distance) {
                        best_distance = path->total_distance;
                        best_support_id = potential->id;
                    }
                    free_path_result(path);
                }
                potential = potential->next;
            }

            AllocationResult* res = &(*results)[*result_count];
            res->request_id = curr->id;
            res->affected_city_id = curr->city_id;
            res->support_city_id = best_support_id;
            res->distance = best_distance;

            if (best_support_id != -1) {
                City* support = find_city_by_id(best_support_id);
                support->resources -= curr->required_resources;
                res->allocated_resources = curr->required_resources;
                strcpy(res->status, "allocated");
                strcpy(curr->status, "allocated");
            } else {
                res->allocated_resources = 0;
                strcpy(res->status, "no_resources");
            }

            (*result_count)++;
        }
        curr = curr->next;
    }
}

DisasterRequest* get_all_requests() {
    return g_request_queue ? g_request_queue->head : NULL;
}

void free_request_queue() {
    if (g_request_queue == NULL) return;

    DisasterRequest* curr = g_request_queue->head;
    while (curr != NULL) {
        DisasterRequest* temp = curr;
        curr = curr->next;
        free(temp);
    }
    
    free(g_request_queue);
    g_request_queue = NULL;
}