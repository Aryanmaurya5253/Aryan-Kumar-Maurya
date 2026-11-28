/*
 * routing.c — Campus Library Network & Transit Engine (Dijkstra vs Bellman-Ford)
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#include "routing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void campus_network_init(CampusNetwork *net, int num_nodes) {
    if (num_nodes < 1)         num_nodes = 1;
    if (num_nodes > MAX_NODES) num_nodes = MAX_NODES;
    net->total_nodes = num_nodes;
    net->total_edges = 0;

    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            net->adj[i][j] = 0;
        }
        snprintf(net->node_names[i], 64, "Branch %d", i);
    }
}

void campus_network_set_name(CampusNetwork *net, int node_id, const char *name) {
    if (node_id >= 0 && node_id < net->total_nodes) {
        strncpy(net->node_names[node_id], name, 63);
        net->node_names[node_id][63] = '\0';
    }
}

void campus_network_add_link(CampusNetwork *net, int u, int v, int travel_time) {
    if (u >= 0 && u < net->total_nodes &&
        v >= 0 && v < net->total_nodes &&
        travel_time != 0 &&
        net->adj[u][v] == 0 &&
        net->total_edges < MAX_EDGES) {

        net->adj[u][v] = travel_time;
        net->edges[net->total_edges].source = u;
        net->edges[net->total_edges].destination = v;
        net->edges[net->total_edges].travel_time = travel_time;
        net->total_edges++;
    }
}

int campus_network_load_file(CampusNetwork *net, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    int V, E;
    char line[256];

    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;
        if (sscanf(line, "%d %d", &V, &E) == 2) break;
    }

    campus_network_init(net, V);

    for (int i = 0; i < V; i++) {
        if (!fgets(line, sizeof(line), fp)) break;
        int id;
        char name[64];
        if (sscanf(line, "%d %63[^\r\n]", &id, name) >= 1) {
            campus_network_set_name(net, id, name);
        }
    }

    for (int i = 0; i < E; i++) {
        if (!fgets(line, sizeof(line), fp)) break;
        int u, v, w;
        if (sscanf(line, "%d %d %d", &u, &v, &w) == 3) {
            campus_network_add_link(net, u, v, w);
        }
    }

    fclose(fp);
    return 1;
}

void campus_network_display(const CampusNetwork *net) {
    printf("\n======= CAMPUS LIBRARY TRANSIT NETWORK =======\n");
    printf(" Total Branches / Locations : %d\n", net->total_nodes);
    printf(" Total Courier Transit Links : %d\n", net->total_edges);
    printf(" Branch Directory:\n");
    for (int i = 0; i < net->total_nodes; i++) {
        printf("   [%2d] %s\n", i, net->node_names[i]);
    }
    printf("==============================================\n");
}

/* ==========================================================================
 * DIJKSTRA'S ALGORITHM (Greedy Paradigm)
 * Time: O(V^2) using adjacency matrix. Correct for non-negative weights.
 * ========================================================================== */

RouteResult routing_dijkstra(const CampusNetwork *net, int source, int destination) {
    RouteResult res;
    memset(&res, 0, sizeof(RouteResult));
    int V = net->total_nodes;

    if (source < 0 || source >= V || destination < 0 || destination >= V) {
        res.total_travel_time = ROUTE_INF;
        return res;
    }

    int dist[MAX_NODES];
    int visited[MAX_NODES];
    int parent[MAX_NODES];

    for (int i = 0; i < V; i++) {
        dist[i] = ROUTE_INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (int count = 0; count < V; count++) {
        int u = -1;
        int min_d = ROUTE_INF;
        for (int v = 0; v < V; v++) {
            res.vertex_scan_checks++;
            if (!visited[v] && dist[v] < min_d) {
                min_d = dist[v];
                u = v;
            }
        }
        if (u == -1 || u == destination) break;
        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && net->adj[u][v] > 0) {
                res.relaxation_checks++;
                if (dist[u] + net->adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + net->adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    res.total_travel_time = dist[destination];
    if (dist[destination] < ROUTE_INF) {
        res.is_reachable = 1;
        int temp[MAX_NODES];
        int count = 0;
        int curr = destination;
        while (curr != -1) {
            temp[count++] = curr;
            curr = parent[curr];
        }
        res.path_length = count;
        for (int i = 0; i < count; i++) {
            res.path[i] = temp[count - 1 - i];
        }
    }
    return res;
}

/* ==========================================================================
 * BELLMAN-FORD ALGORITHM (Dynamic Programming Paradigm)
 * Time: O(V * E). Handles arbitrary weights and detects negative cycles.
 * ========================================================================== */

RouteResult routing_bellman_ford(const CampusNetwork *net, int source, int destination) {
    RouteResult res;
    memset(&res, 0, sizeof(RouteResult));
    int V = net->total_nodes;
    int E = net->total_edges;

    if (source < 0 || source >= V || destination < 0 || destination >= V) {
        res.total_travel_time = ROUTE_INF;
        return res;
    }

    int dist[MAX_NODES];
    int parent[MAX_NODES];

    for (int i = 0; i < V; i++) {
        dist[i] = ROUTE_INF;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (int i = 1; i <= V - 1; i++) {
        int updated = 0;
        for (int j = 0; j < E; j++) {
            res.relaxation_checks++;
            int u = net->edges[j].source;
            int v = net->edges[j].destination;
            int w = net->edges[j].travel_time;
            if (dist[u] != ROUTE_INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                updated = 1;
            }
        }
        if (!updated) break;
    }

    /* Negative cycle check */
    for (int j = 0; j < E; j++) {
        int u = net->edges[j].source;
        int v = net->edges[j].destination;
        int w = net->edges[j].travel_time;
        if (dist[u] != ROUTE_INF && dist[u] + w < dist[v]) {
            res.has_negative_cycle = 1;
            res.is_reachable = 0;
            res.total_travel_time = ROUTE_INF;
            return res;
        }
    }

    res.total_travel_time = dist[destination];
    if (dist[destination] < ROUTE_INF) {
        res.is_reachable = 1;
        int temp[MAX_NODES];
        int count = 0;
        int curr = destination;
        while (curr != -1) {
            temp[count++] = curr;
            curr = parent[curr];
        }
        res.path_length = count;
        for (int i = 0; i < count; i++) {
            res.path[i] = temp[count - 1 - i];
        }
    }
    return res;
}
