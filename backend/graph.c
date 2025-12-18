#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

Graph* g_graph = NULL;

void init_graph() {
    if (g_graph == NULL) {
        g_graph = (Graph*)malloc(sizeof(Graph));
        g_graph->cities = NULL;
        g_graph->adj_lists = NULL;
        g_graph->city_count = 0;
    }
}

int add_city(const char* name, int pop, int damage, int res, double lat, double lon) {
    City* new_city = (City*)malloc(sizeof(City));
    new_city->id = g_graph->city_count;
    strcpy(new_city->name, name);
    new_city->population = pop;
    new_city->damage_level = damage;
    new_city->resources = res;
    new_city->latitude = lat;
    new_city->longitude = lon;
    new_city->next = NULL;

    // Add to cities linked list
    if (g_graph->cities == NULL) {
        g_graph->cities = new_city;
    } else {
        City* curr = g_graph->cities;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = new_city;
    }

    // Create adjacency list for this city
    AdjList* new_adj = (AdjList*)malloc(sizeof(AdjList));
    new_adj->city_id = new_city->id;
    new_adj->head = NULL;
    new_adj->next = NULL;

    if (g_graph->adj_lists == NULL) {
        g_graph->adj_lists = new_adj;
    } else {
        AdjList* curr = g_graph->adj_lists;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = new_adj;
    }

    g_graph->city_count++;
    return new_city->id;
}

void add_road(int src, int dest, int dist) {
    // Find adjacency list for src
    AdjList* src_adj = g_graph->adj_lists;
    while (src_adj != NULL && src_adj->city_id != src) {
        src_adj = src_adj->next;
    }

    if (src_adj != NULL) {
        Edge* new_edge = (Edge*)malloc(sizeof(Edge));
        new_edge->dest_id = dest;
        new_edge->distance = dist;
        new_edge->next = src_adj->head;
        src_adj->head = new_edge;
    }

    // Add reverse edge (undirected graph)
    AdjList* dest_adj = g_graph->adj_lists;
    while (dest_adj != NULL && dest_adj->city_id != dest) {
        dest_adj = dest_adj->next;
    }

    if (dest_adj != NULL) {
        Edge* new_edge = (Edge*)malloc(sizeof(Edge));
        new_edge->dest_id = src;
        new_edge->distance = dist;
        new_edge->next = dest_adj->head;
        dest_adj->head = new_edge;
    }
}

City* find_city_by_id(int id) {
    City* curr = g_graph->cities;
    while (curr != NULL) {
        if (curr->id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

City* find_city_by_name(const char* name) {
    City* curr = g_graph->cities;
    while (curr != NULL) {
        if (strcmp(curr->name, name) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

Edge* get_edges(int city_id) {
    AdjList* curr = g_graph->adj_lists;
    while (curr != NULL) {
        
        if (curr->city_id == city_id) {
            return curr->head;
        }
        curr = curr->next;
    }
    return NULL;
}

void free_graph() {
    if (g_graph == NULL) return;

    // Free cities
    City* city = g_graph->cities;
    while (city != NULL) {
        City* temp = city;
        city = city->next;
        free(temp);
    }

    // Free adjacency lists and edges
    AdjList* adj = g_graph->adj_lists;
    while (adj != NULL) {
        Edge* edge = adj->head;
        while (edge != NULL) {
            Edge* temp = edge;
            edge = edge->next;
            free(temp);
        }
        AdjList* temp = adj;
        adj = adj->next;
        free(temp);
    }

    free(g_graph);
    g_graph = NULL;
}