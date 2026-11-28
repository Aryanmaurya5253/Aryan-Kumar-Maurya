/*
 * workbench.h — Complete DAA Syllabus Workbench
 * Digital Library Search and Recommendation Engine
 *
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#ifndef WORKBENCH_H
#define WORKBENCH_H

#define WB_MAX_N   64
#define WB_MAX_STR 256
#define HUF_MAX    256

/* --- Divide & Conquer --- */
int       dc_max_subarray(int arr[], int n, int *left_idx, int *right_idx);
long long dc_fast_power(long long base, int exp, long long mod);
int       dc_celebrity(int knows[WB_MAX_N][WB_MAX_N], int n);
void      dc_matrix_multiply_classical(int A[][WB_MAX_N], int B[][WB_MAX_N], int C[][WB_MAX_N], int n);
void      dc_matrix_multiply_strassen(int A[][WB_MAX_N], int B[][WB_MAX_N], int C[][WB_MAX_N], int n);

/* --- Greedy Methods --- */
typedef struct { int start, finish; } Activity;
int  greedy_activity_selection(Activity acts[], int n, int selected[]);
int  greedy_interval_partitioning(Activity acts[], int n, int assignment[]);

typedef struct { int freq; char symbol; int left, right; } HuffNode;
void greedy_huffman_codes(int freq[], int n, char codes[HUF_MAX][WB_MAX_N]);
int  greedy_prim(int adj[][WB_MAX_N], int n);
int  greedy_kruskal(int adj[][WB_MAX_N], int n);

/* --- Dynamic Programming (Additional) --- */
int  dp_matrix_chain(int dims[], int n);
int  dp_lcs(const char *X, const char *Y, char result[], int max_result);
int  dp_optimal_bst(double p[], double q[], int n);
int  dp_floyd_warshall(int adj[][WB_MAX_N], int n, int dist[][WB_MAX_N]);
int  dp_tsp(int adj[][WB_MAX_N], int n);

/* --- Backtracking --- */
int  bt_n_queens(int n, int solutions[][WB_MAX_N]);
int  bt_sum_of_subsets(int arr[], int n, int target, int result_sets[][WB_MAX_N]);
int  bt_knapsack(int weights[], int values[], int n, int capacity, int solution[]);

/* --- Branch and Bound --- */
int  bnb_fifo_tsp(int adj[][WB_MAX_N], int n);
int  bnb_lifo_tsp(int adj[][WB_MAX_N], int n);
int  bnb_leastcost_tsp(int adj[][WB_MAX_N], int n);

/* --- Flow and Matching --- */
int  flow_ford_fulkerson(int cap[][WB_MAX_N], int n, int source, int sink);
int  match_bipartite(int biadj[][WB_MAX_N], int left_n, int right_n);

/* --- Number Theory --- */
long long nt_chinese_remainder(long long remainders[], long long moduli[], int n);

/* --- String Matching (Additional) --- */
typedef struct {
    int match_indices[WB_MAX_STR];
    int match_count;
    int hash_comparisons;
} WBSearchResult;

WBSearchResult sm_rabin_karp(const char *text, const char *pattern);
WBSearchResult sm_finite_automaton(const char *text, const char *pattern);

/* Interactive console menu for the workbench */
void workbench_menu(void);

#endif /* WORKBENCH_H */
