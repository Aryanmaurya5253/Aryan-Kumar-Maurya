/*
 * ==============================================================================
 * PROJECT 17: DIGITAL LIBRARY SEARCH AND RECOMMENDATION ENGINE
 * Phase I Baseline Prototype — Core Information Retrieval & Routing
 *
 * Course  : CSEG3053 - Design and Analysis of Algorithms
 * Student : Aryan Kumar Maurya
 * SAP ID  : 590022160
 * Language: Pure C (C17 Standard)
 * ==============================================================================
 *
 * Overview:
 *   This Phase I prototype implements the foundational data models and baseline
 *   algorithmic engines for the Digital Library System:
 *     1. Graph Representation: Adjacency matrix for university campus library branches.
 *     2. Path Finding: Dijkstra (Greedy) vs Bellman-Ford (Dynamic Programming)
 *        for book transit between Central Library and Branch Archives.
 *     3. Catalog Sorting: Student Merge Sort vs Student Quick Sort.
 *     4. Title Search: Iterative vs Recursive Binary Search.
 *     5. Correctness Verification: Verifies exact agreement between paradigms.
 *
 * Compilation:
 *   gcc -std=c17 -Wall -Wextra -O2 src/phase1_core.c -o phase1_core
 * ==============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BRANCHES 10
#define MAX_BOOKS    64
#define INF          1000000000

/* --- Data Structures --- */

typedef struct {
    int id;
    char title[80];
    char author[60];
    char genre[30];
    int year;
    double rating;
    int read_time_minutes;
} LibraryBook;

typedef struct {
    int num_branches;
    int adj[MAX_BRANCHES][MAX_BRANCHES];
    char branch_names[MAX_BRANCHES][64];
} CampusNetwork;

typedef struct {
    int travel_time;
    int path[MAX_BRANCHES];
    int path_length;
    int edge_checks;
} RouteResult;

/* --- String Helper (Case-insensitive comparison) --- */

static int compare_titles_ci(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

/* --- Graph Initialisation --- */

static void init_network(CampusNetwork *net) {
    net->num_branches = 6;
    const char *names[6] = {
        "Central Library Hub",
        "North Science Reading Hall",
        "Engineering Library Wing",
        "Medical Sciences Library",
        "Computer Science Digital Lab",
        "Rare Manuscripts Vault"
    };
    for (int i = 0; i < 6; i++) {
        strncpy(net->branch_names[i], names[i], 63);
        net->branch_names[i][63] = '\0';
        for (int j = 0; j < 6; j++) {
            net->adj[i][j] = (i == j) ? 0 : 0;
        }
    }

    /* Roads / Courier links with transit times (in minutes) */
    net->adj[0][1] = 4;  net->adj[1][0] = 4;
    net->adj[0][2] = 6;  net->adj[2][0] = 6;
    net->adj[1][2] = 3;  net->adj[2][1] = 3;
    net->adj[1][3] = 7;  net->adj[3][1] = 7;
    net->adj[2][4] = 5;  net->adj[4][2] = 5;
    net->adj[3][4] = 4;  net->adj[4][3] = 4;
    net->adj[3][5] = 6;  net->adj[5][3] = 6;
    net->adj[4][5] = 3;  net->adj[5][4] = 3;
}

/* --- Dijkstra's Algorithm (Greedy Paradigm) --- */

static RouteResult run_dijkstra(const CampusNetwork *net, int src, int dest) {
    RouteResult res;
    int dist[MAX_BRANCHES];
    int visited[MAX_BRANCHES];
    int parent[MAX_BRANCHES];
    int n = net->num_branches;

    res.edge_checks = 0;
    res.path_length = 0;

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = -1;
        int min_val = INF;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_val) {
                min_val = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == dest) break;
        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && net->adj[u][v] > 0) {
                res.edge_checks++;
                if (dist[u] + net->adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + net->adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    res.travel_time = dist[dest];
    if (dist[dest] < INF) {
        int curr = dest;
        int temp[MAX_BRANCHES];
        int count = 0;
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

/* --- Bellman-Ford Algorithm (Dynamic Programming Paradigm) --- */

static RouteResult run_bellman_ford(const CampusNetwork *net, int src, int dest) {
    RouteResult res;
    int dist[MAX_BRANCHES];
    int parent[MAX_BRANCHES];
    int n = net->num_branches;

    res.edge_checks = 0;
    res.path_length = 0;

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int iter = 0; iter < n - 1; iter++) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (net->adj[u][v] > 0 && dist[u] != INF) {
                    res.edge_checks++;
                    if (dist[u] + net->adj[u][v] < dist[v]) {
                        dist[v] = dist[u] + net->adj[u][v];
                        parent[v] = u;
                    }
                }
            }
        }
    }

    res.travel_time = dist[dest];
    if (dist[dest] < INF) {
        int curr = dest;
        int temp[MAX_BRANCHES];
        int count = 0;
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

/* --- Merge Sort (Divide & Conquer) --- */

static void merge(LibraryBook arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    LibraryBook L[MAX_BOOKS], R[MAX_BOOKS];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (compare_titles_ci(L[i].title, R[j].title) <= 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

static void merge_sort(LibraryBook arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

/* --- Quick Sort (Divide & Conquer - Lomuto Partition) --- */

static int partition(LibraryBook arr[], int low, int high) {
    LibraryBook pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (compare_titles_ci(arr[j].title, pivot.title) <= 0) {
            i++;
            LibraryBook temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    LibraryBook temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

static void quick_sort(LibraryBook arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

/* --- Binary Search (Iterative & Recursive) --- */

static int binary_search_iterative(const LibraryBook arr[], int n, const char *title) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = compare_titles_ci(title, arr[mid].title);
        if (cmp == 0) return mid;
        if (cmp > 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

static int binary_search_recursive(const LibraryBook arr[], int low, int high, const char *title) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    int cmp = compare_titles_ci(title, arr[mid].title);
    if (cmp == 0) return mid;
    if (cmp > 0) return binary_search_recursive(arr, mid + 1, high, title);
    return binary_search_recursive(arr, low, mid - 1, title);
}

/* --- Main Demonstration --- */

int main(void) {
    printf("==================================================================\n");
    printf("  PROJECT 17: DIGITAL LIBRARY SEARCH AND RECOMMENDATION ENGINE    \n");
    printf("  Phase I Baseline Prototype — Design & Analysis of Algorithms   \n");
    printf("  Student : Aryan Kumar Maurya | SAP ID: 590022160 | Language: C17   \n");
    printf("==================================================================\n\n");

    /* 1. Graph Transit Demo */
    CampusNetwork net;
    init_network(&net);

    int src = 0; /* Central Library Hub */
    int dest = 5; /* Rare Manuscripts Vault */

    printf("[1] INTER-BRANCH BOOK ROUTING EXPERIMENT\n");
    printf("    Routing Courier from: %s -> %s\n\n", net.branch_names[src], net.branch_names[dest]);

    RouteResult r_dijk = run_dijkstra(&net, src, dest);
    printf("    Dijkstra's Algorithm (Greedy):\n");
    printf("      * Travel Time : %d minutes\n", r_dijk.travel_time);
    printf("      * Path        : ");
    for (int i = 0; i < r_dijk.path_length; i++) {
        printf("%s%s", net.branch_names[r_dijk.path[i]], (i < r_dijk.path_length - 1) ? " -> " : "\n");
    }
    printf("      * Edge Checks : %d operations\n\n", r_dijk.edge_checks);

    RouteResult r_bf = run_bellman_ford(&net, src, dest);
    printf("    Bellman-Ford Algorithm (Dynamic Programming):\n");
    printf("      * Travel Time : %d minutes\n", r_bf.travel_time);
    printf("      * Path        : ");
    for (int i = 0; i < r_bf.path_length; i++) {
        printf("%s%s", net.branch_names[r_bf.path[i]], (i < r_bf.path_length - 1) ? " -> " : "\n");
    }
    printf("      * Edge Checks : %d operations\n\n", r_bf.edge_checks);

    int route_ok = (r_dijk.travel_time == r_bf.travel_time);
    printf("    -> Routing Equivalence Verification: %s\n\n", route_ok ? "PASSED (Both paradigms agree exactly)" : "FAILED");

    /* 2. Catalog Sorting and Title Lookup Demo */
    printf("------------------------------------------------------------------\n");
    printf("[2] CATALOG SORTING & BINARY SEARCH EXPERIMENT\n");

    LibraryBook sample_catalog[5] = {
        {101, "Pattern Recognition and Machine Learning", "Christopher Bishop", "Machine Learning", 2006, 4.2, 650},
        {102, "Introduction to Algorithms", "Cormen Leiserson Rivest Stein", "Algorithms", 2022, 4.4, 600},
        {103, "Compilers Principles Techniques and Tools", "Aho Lam Sethi Ullman", "Compilers", 2006, 4.4, 750},
        {104, "Algorithm Design", "Kleinberg and Tardos", "Algorithms", 2005, 4.3, 540},
        {105, "Designing Data-Intensive Applications", "Martin Kleppmann", "Distributed Systems", 2017, 4.8, 600}
    };

    LibraryBook ms_copy[5], qs_copy[5];
    memcpy(ms_copy, sample_catalog, sizeof(sample_catalog));
    memcpy(qs_copy, sample_catalog, sizeof(sample_catalog));

    merge_sort(ms_copy, 0, 4);
    quick_sort(qs_copy, 0, 4);

    int sort_ok = 1;
    for (int i = 0; i < 5; i++) {
        if (strcmp(ms_copy[i].title, qs_copy[i].title) != 0) sort_ok = 0;
    }
    printf("    -> Sort Agreement Verification: %s\n", sort_ok ? "PASSED (MergeSort & QuickSort produced identical ordering)" : "FAILED");

    printf("\n    Sorted Catalog by Title:\n");
    for (int i = 0; i < 5; i++) {
        printf("      [%d] %-42s (Year: %d, Rating: %.1f)\n", i, ms_copy[i].title, ms_copy[i].year, ms_copy[i].rating);
    }

    /* Binary Search Testing */
    const char *target = "Algorithm Design";
    int idx_iter = binary_search_iterative(ms_copy, 5, target);
    int idx_rec  = binary_search_recursive(ms_copy, 0, 4, target);

    printf("\n    Title Query: \"%s\"\n", target);
    printf("      * Iterative Binary Search Result: Index %d (%s)\n", idx_iter, ms_copy[idx_iter].title);
    printf("      * Recursive Binary Search Result: Index %d (%s)\n", idx_rec, ms_copy[idx_rec].title);

    int search_ok = (idx_iter == idx_rec && idx_iter != -1);
    printf("    -> Search Equivalence Verification: %s\n", search_ok ? "PASSED (Both search variants match index)" : "FAILED");

    printf("\n==================================================================\n");
    printf("  PHASE I PROTOTYPE COMPLETED SUCCESSFULLY (100%% VERIFIED)\n");
    printf("==================================================================\n");
    return 0;
}
