/*
 * routing.h — Campus Library Network & Transit Engine (Dijkstra vs Bellman-Ford)
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#ifndef ROUTING_H
#define ROUTING_H

#define MAX_NODES 32
#define MAX_EDGES 128
#define ROUTE_INF 1000000000

typedef struct {
    int source;
    int destination;
    int travel_time;
} CampusEdge;

typedef struct {
    int total_nodes;
    int total_edges;
    int adj[MAX_NODES][MAX_NODES];
    char node_names[MAX_NODES][64];
    CampusEdge edges[MAX_EDGES];
} CampusNetwork;

typedef struct {
    int total_travel_time;
    int path[MAX_NODES];
    int path_length;
    int relaxation_checks;
    int vertex_scan_checks;
    int is_reachable;
    int has_negative_cycle;
} RouteResult;

/* Graph initialisation and road/transit management */
void campus_network_init(CampusNetwork *net, int num_nodes);
void campus_network_set_name(CampusNetwork *net, int node_id, const char *name);
void campus_network_add_link(CampusNetwork *net, int u, int v, int travel_time);
int  campus_network_load_file(CampusNetwork *net, const char *filename);
void campus_network_display(const CampusNetwork *net);

/* Routing algorithms */
RouteResult routing_dijkstra(const CampusNetwork *net, int source, int destination);
RouteResult routing_bellman_ford(const CampusNetwork *net, int source, int destination);

#endif /* ROUTING_H */
