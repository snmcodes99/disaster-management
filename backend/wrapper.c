#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "dijkstra.h"
#include "resources.h"
#include "utils.h"

void backend_init() {
    init_graph();
    init_request_queue();
}

int backend_add_city(const char* name, int pop, int damage, int res, double lat, double lon) {
    return add_city(name, pop, damage, res, lat, lon);
}

void backend_add_road(int src, int dest, int dist) {
    add_road(src, dest, dist);
}

char* backend_shortest_path_json(int src, int dest) {
    PathResult* result = dijkstra(src, dest);
    
    if (result == NULL || result->path == NULL) {
        free_path_result(result);
        return strdup("{\"success\": false, \"error\": \"No path found\"}");
    }

    char path_str[4096] = "[";
    for (int i = 0; i < result->path_length; i++) {
        char temp[32];
        sprintf(temp, "%d", result->path[i]);
        strcat(path_str, temp);
        if (i < result->path_length - 1) {
            strcat(path_str, ", ");
        }
    }
    strcat(path_str, "]");

    char* json = build_json_string(
        "{\"success\": true, \"path\": %s, \"distance\": %d}",
        path_str, result->total_distance
    );

    free_path_result(result);
    return json;
}

char* backend_graph_json() {
    char* json = (char*)malloc(100000);
    strcpy(json, "{\"cities\": [");

    City* city = g_graph->cities;
    int first = 1;
    while (city != NULL) {
        if (!first) strcat(json, ", ");
        first = 0;

        char city_json[1024];
        sprintf(city_json, 
            "{\"id\": %d, \"name\": \"%s\", \"population\": %d, \"damage\": %d, "
            "\"resources\": %d, \"lat\": %.6f, \"lon\": %.6f}",
            city->id, city->name, city->population, city->damage_level,
            city->resources, city->latitude, city->longitude
        );
        strcat(json, city_json);
        city = city->next;
    }

    strcat(json, "], \"roads\": [");

    AdjList* adj = g_graph->adj_lists;
    first = 1;
    while (adj != NULL) {
        Edge* edge = adj->head;
        while (edge != NULL) {
            if (adj->city_id < edge->dest_id) {
                if (!first) strcat(json, ", ");
                first = 0;

                char road_json[256];
                sprintf(road_json,
                    "{\"src\": %d, \"dest\": %d, \"distance\": %d}",
                    adj->city_id, edge->dest_id, edge->distance
                );
                strcat(json, road_json);
            }
            edge = edge->next;
        }
        adj = adj->next;
    }

    strcat(json, "]}");
    return json;
}

char* backend_allocate_resources() {
    AllocationResult* results = NULL;
    int count = 0;

    process_allocations(&results, &count);

    char* json = (char*)malloc(50000);
    strcpy(json, "{\"allocations\": [");

    for (int i = 0; i < count; i++) {
        if (i > 0) strcat(json, ", ");

        City* affected = find_city_by_id(results[i].affected_city_id);
        City* support = find_city_by_id(results[i].support_city_id);

        char alloc_json[1024];
        sprintf(alloc_json,
            "{\"request_id\": %d, \"affected_city\": \"%s\", "
            "\"support_city\": \"%s\", \"allocated\": %d, \"distance\": %d, \"status\": \"%s\"}",
            results[i].request_id,
            affected ? affected->name : "unknown",
            support ? support->name : "none",
            results[i].allocated_resources,
            results[i].distance,
            results[i].status
        );
        strcat(json, alloc_json);
    }

    strcat(json, "]}");

    if (results != NULL) {
        free(results);
    }

    return json;
}

int backend_add_request(int city_id, int priority, int required_resources) {
    return add_disaster_request(city_id, priority, required_resources);
}

char* backend_get_requests_json() {
    char* json = (char*)malloc(50000);
    strcpy(json, "{\"requests\": [");

    DisasterRequest* req = get_all_requests();
    int first = 1;
    while (req != NULL) {
        if (!first) strcat(json, ", ");
        first = 0;

        City* city = find_city_by_id(req->city_id);
        char req_json[512];
        sprintf(req_json,
            "{\"id\": %d, \"city_id\": %d, \"city_name\": \"%s\", "
            "\"priority\": %d, \"required\": %d, \"status\": \"%s\"}",
            req->id, req->city_id, city ? city->name : "unknown",
            req->priority, req->required_resources, req->status
        );
        strcat(json, req_json);
        req = req->next;
    }

    strcat(json, "]}");
    return json;
}