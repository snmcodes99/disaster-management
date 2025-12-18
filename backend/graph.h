#ifndef GRAPH_H
#define GRAPH_H

// City node structure
typedef struct City {
    int id;
    char name[100];
    int population;
    int damage_level;
    int resources;
    double latitude;
    double longitude;
    struct City* next;
} City;

// Edge node for adjacency list
typedef struct Edge {
    int dest_id;
    int distance;
    struct Edge* next;
} Edge;

// Adjacency list node
typedef struct AdjList {
    int city_id;
    Edge* head;
    struct AdjList* next;
} AdjList;

// Graph structure
typedef struct Graph {
    City* cities;
    AdjList* adj_lists;
    int city_count;
} Graph;

// Global graph instance
extern Graph* g_graph;

// Function declarations
void init_graph();
int add_city(const char* name, int pop, int damage, int res, double lat, double lon);
void add_road(int src, int dest, int dist);
City* find_city_by_id(int id);
City* find_city_by_name(const char* name);
Edge* get_edges(int city_id);
void free_graph();

#endif