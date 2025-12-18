#ifndef RESOURCES_H
#define RESOURCES_H

// Disaster request node
typedef struct DisasterRequest {
    int id;
    int city_id;
    int priority;
    int required_resources;
    char status[20];
    struct DisasterRequest* next;
} DisasterRequest;

// Request queue structure
typedef struct RequestQueue {
    DisasterRequest* head;
    int count;
} RequestQueue;

// Allocation result
typedef struct AllocationResult {
    int request_id;
    int affected_city_id;
    int support_city_id;
    int allocated_resources;
    int distance;
    char status[50];
} AllocationResult;

// Global request queue
extern RequestQueue* g_request_queue;

// Function declarations
void init_request_queue();
int add_disaster_request(int city_id, int priority, int required_resources);
void process_allocations(AllocationResult** results, int* result_count);
DisasterRequest* get_all_requests();
void free_request_queue();

#endif