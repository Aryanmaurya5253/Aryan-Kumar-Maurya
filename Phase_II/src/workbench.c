/*
 * workbench.c — Complete DAA Syllabus Workbench Implementation
 * Digital Library Search and Recommendation Engine
 *
 * Student : Aryan Kumar Maurya
 * SAP ID  : 590022160
 * Course  : CSEG3053 — Design and Analysis of Algorithms
 * Language: Pure C (C17 Standard)
 */

#include "workbench.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WB_INF  1000000000
#define WB_NINF (-1000000000)

static int wb_max2(int a, int b) { return a > b ? a : b; }
static int wb_min2(int a, int b) { return a < b ? a : b; }

/* =========================================================================
 * DIVIDE & CONQUER
 * ========================================================================= */

typedef struct { int sum, left, right; } _SubResult;

static _SubResult _crossing(int arr[], int lo, int mid, int hi) {
    int lsum = WB_NINF, sum = 0, best_l = mid;
    for (int i = mid; i >= lo; --i) {
        sum += arr[i];
        if (sum > lsum) { lsum = sum; best_l = i; }
    }
    int rsum = WB_NINF; sum = 0;
    int best_r = mid + 1;
    for (int i = mid + 1; i <= hi; ++i) {
        sum += arr[i];
        if (sum > rsum) { rsum = sum; best_r = i; }
    }
    return (_SubResult){ lsum + rsum, best_l, best_r };
}

static _SubResult _max_sub(int arr[], int lo, int hi) {
    if (lo == hi) return (_SubResult){ arr[lo], lo, hi };
    int mid = lo + (hi - lo) / 2;
    _SubResult L = _max_sub(arr, lo, mid);
    _SubResult R = _max_sub(arr, mid + 1, hi);
    _SubResult C = _crossing(arr, lo, mid, hi);
    if (L.sum >= R.sum && L.sum >= C.sum) return L;
    if (R.sum >= L.sum && R.sum >= C.sum) return R;
    return C;
}

int dc_max_subarray(int arr[], int n, int *left_idx, int *right_idx) {
    if (n <= 0) { *left_idx = *right_idx = -1; return 0; }
    _SubResult r = _max_sub(arr, 0, n - 1);
    *left_idx  = r.left;
    *right_idx = r.right;
    return r.sum;
}

long long dc_fast_power(long long base, int exp, long long mod) {
    if (mod <= 1) return 0;
    if (exp < 0) return 0;
    base = (base % mod + mod) % mod;
    if (exp == 0) return 1 % mod;
    if (exp % 2 == 0) {
        long long half = dc_fast_power(base, exp / 2, mod);
        return (half * half) % mod;
    }
    return (base * dc_fast_power(base, exp - 1, mod)) % mod;
}

int dc_celebrity(int knows[WB_MAX_N][WB_MAX_N], int n) {
    if (n <= 0) return -1;
    int cand = 0;
    for (int i = 1; i < n; ++i) {
        if (knows[cand][i]) cand = i;
    }
    for (int i = 0; i < n; ++i) {
        if (i == cand) continue;
        if (knows[cand][i] || !knows[i][cand]) return -1;
    }
    return cand;
}

void dc_matrix_multiply_classical(int A[][WB_MAX_N], int B[][WB_MAX_N], int C[][WB_MAX_N], int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < n; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

static void _strassen(int A[][WB_MAX_N], int B[][WB_MAX_N], int C[][WB_MAX_N], int n) {
    if (n <= 2 || n % 2 != 0) {
        dc_matrix_multiply_classical(A, B, C, n);
        return;
    }
    int h = n / 2;
    int M1[WB_MAX_N][WB_MAX_N], M2[WB_MAX_N][WB_MAX_N];
    int M3[WB_MAX_N][WB_MAX_N], M4[WB_MAX_N][WB_MAX_N];
    int M5[WB_MAX_N][WB_MAX_N], M6[WB_MAX_N][WB_MAX_N];
    int M7[WB_MAX_N][WB_MAX_N];
    int T1[WB_MAX_N][WB_MAX_N], T2[WB_MAX_N][WB_MAX_N];

    /* M1 = (A11+A22)*(B11+B22) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i][j]   + A[i+h][j+h];
        T2[i][j] = B[i][j]   + B[i+h][j+h];
    }
    _strassen(T1, T2, M1, h);

    /* M2 = (A21+A22)*B11 */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i+h][j] + A[i+h][j+h];
        T2[i][j] = B[i][j];
    }
    _strassen(T1, T2, M2, h);

    /* M3 = A11*(B12-B22) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i][j];
        T2[i][j] = B[i][j+h] - B[i+h][j+h];
    }
    _strassen(T1, T2, M3, h);

    /* M4 = A22*(B21-B11) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i+h][j+h];
        T2[i][j] = B[i+h][j] - B[i][j];
    }
    _strassen(T1, T2, M4, h);

    /* M5 = (A11+A12)*B22 */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i][j]   + A[i][j+h];
        T2[i][j] = B[i+h][j+h];
    }
    _strassen(T1, T2, M5, h);

    /* M6 = (A21-A11)*(B11+B12) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i+h][j] - A[i][j];
        T2[i][j] = B[i][j]   + B[i][j+h];
    }
    _strassen(T1, T2, M6, h);

    /* M7 = (A12-A22)*(B21+B22) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        T1[i][j] = A[i][j+h] - A[i+h][j+h];
        T2[i][j] = B[i+h][j] + B[i+h][j+h];
    }
    _strassen(T1, T2, M7, h);

    /* C matrix assembly */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        C[i][j]       = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];
        C[i][j+h]     = M3[i][j] + M5[i][j];
        C[i+h][j]     = M2[i][j] + M4[i][j];
        C[i+h][j+h]   = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
    }
}

void dc_matrix_multiply_strassen(int A[][WB_MAX_N], int B[][WB_MAX_N], int C[][WB_MAX_N], int n) {
    _strassen(A, B, C, n);
}

/* =========================================================================
 * GREEDY METHODS
 * ========================================================================= */

typedef struct { Activity act; int orig_idx; } _ActIdx;

static int _cmp_act_finish(const void *a, const void *b) {
    return ((const _ActIdx *)a)->act.finish - ((const _ActIdx *)b)->act.finish;
}

static int _cmp_act_start(const void *a, const void *b) {
    return ((const _ActIdx *)a)->act.start - ((const _ActIdx *)b)->act.start;
}

int greedy_activity_selection(Activity acts[], int n, int selected[]) {
    if (n <= 0) return 0;
    _ActIdx tmp[WB_MAX_N];
    for (int i = 0; i < n; ++i) { tmp[i].act = acts[i]; tmp[i].orig_idx = i; }
    qsort(tmp, (size_t)n, sizeof(_ActIdx), _cmp_act_finish);

    int count = 0;
    int last_finish = -1;
    for (int i = 0; i < n; ++i) {
        if (tmp[i].act.start >= last_finish) {
            selected[count++] = tmp[i].orig_idx;
            last_finish = tmp[i].act.finish;
        }
    }
    return count;
}

int greedy_interval_partitioning(Activity acts[], int n, int assignment[]) {
    if (n <= 0) return 0;
    _ActIdx tmp[WB_MAX_N];
    for (int i = 0; i < n; ++i) { tmp[i].act = acts[i]; tmp[i].orig_idx = i; }
    qsort(tmp, (size_t)n, sizeof(_ActIdx), _cmp_act_start);

    int room_finish[WB_MAX_N];
    int num_rooms = 0;

    for (int i = 0; i < n; ++i) {
        int assigned = -1;
        for (int r = 0; r < num_rooms; ++r) {
            if (room_finish[r] <= tmp[i].act.start) {
                assigned = r;
                break;
            }
        }
        if (assigned == -1) {
            assigned = num_rooms++;
            room_finish[assigned] = -1;
        }
        room_finish[assigned] = tmp[i].act.finish;
        assignment[tmp[i].orig_idx] = assigned;
    }
    return num_rooms;
}

#define HUF_POOL (HUF_MAX * 2 + 4)
static HuffNode _huf_pool[HUF_POOL];
static int      _huf_heap[HUF_POOL];
static int      _huf_sz;

static void _huf_swap(int i, int j) {
    int t = _huf_heap[i]; _huf_heap[i] = _huf_heap[j]; _huf_heap[j] = t;
}

static void _huf_up(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (_huf_pool[_huf_heap[p]].freq <= _huf_pool[_huf_heap[i]].freq) break;
        _huf_swap(i, p);
        i = p;
    }
}

static void _huf_down(int i) {
    while (1) {
        int s = i, l = 2*i+1, r = 2*i+2;
        if (l < _huf_sz && _huf_pool[_huf_heap[l]].freq < _huf_pool[_huf_heap[s]].freq) s = l;
        if (r < _huf_sz && _huf_pool[_huf_heap[r]].freq < _huf_pool[_huf_heap[s]].freq) s = r;
        if (s == i) break;
        _huf_swap(i, s);
        i = s;
    }
}

static int _huf_pop(void) {
    int top = _huf_heap[0];
    _huf_heap[0] = _huf_heap[--_huf_sz];
    _huf_down(0);
    return top;
}

static void _huf_push(int idx) {
    _huf_heap[_huf_sz++] = idx;
    _huf_up(_huf_sz - 1);
}

static void _huf_traverse(int node, char buf[], int depth, char codes[HUF_MAX][WB_MAX_N]) {
    if (node == -1) return;
    if (_huf_pool[node].left == -1 && _huf_pool[node].right == -1) {
        buf[depth] = '\0';
        int sym = (unsigned char)_huf_pool[node].symbol;
        if (sym >= 0 && sym < HUF_MAX) {
            strncpy(codes[sym], buf, WB_MAX_N - 1);
            codes[sym][WB_MAX_N - 1] = '\0';
        }
        return;
    }
    buf[depth] = '0'; _huf_traverse(_huf_pool[node].left,  buf, depth+1, codes);
    buf[depth] = '1'; _huf_traverse(_huf_pool[node].right, buf, depth+1, codes);
}

void greedy_huffman_codes(int freq[], int n, char codes[HUF_MAX][WB_MAX_N]) {
    for (int i = 0; i < HUF_MAX; ++i) codes[i][0] = '\0';
    if (n <= 0) return;

    int pool_top = 0;
    _huf_sz = 0;

    for (int i = 0; i < n && i < HUF_MAX; ++i) {
        if (freq[i] <= 0) continue;
        _huf_pool[pool_top] = (HuffNode){ .freq=freq[i], .symbol=(char)i, .left=-1, .right=-1 };
        _huf_push(pool_top++);
    }

    if (_huf_sz == 1) {
        int sym = (unsigned char)_huf_pool[_huf_heap[0]].symbol;
        if (sym < HUF_MAX) { codes[sym][0]='0'; codes[sym][1]='\0'; }
        return;
    }

    while (_huf_sz > 1) {
        int l = _huf_pop();
        int r = _huf_pop();
        _huf_pool[pool_top] = (HuffNode){
            .freq   = _huf_pool[l].freq + _huf_pool[r].freq,
            .symbol = '\0', .left = l, .right = r
        };
        _huf_push(pool_top++);
    }

    char buf[WB_MAX_N];
    _huf_traverse(_huf_heap[0], buf, 0, codes);
}

int greedy_prim(int adj[][WB_MAX_N], int n) {
    int key[WB_MAX_N], inMST[WB_MAX_N];
    for (int i = 0; i < n; ++i) { key[i] = WB_INF; inMST[i] = 0; }
    key[0] = 0;
    int total = 0;

    for (int iter = 0; iter < n; ++iter) {
        int u = -1;
        for (int v = 0; v < n; ++v)
            if (!inMST[v] && (u == -1 || key[v] < key[u])) u = v;
        if (u == -1) break;
        inMST[u] = 1;
        total += key[u];

        for (int v = 0; v < n; ++v) {
            if (!inMST[v] && adj[u][v] > 0 && adj[u][v] < key[v])
                key[v] = adj[u][v];
        }
    }
    return total;
}

typedef struct { int u, v, w; } _Edge;

static int _cmp_edge(const void *a, const void *b) {
    return ((const _Edge*)a)->w - ((const _Edge*)b)->w;
}

static int _parent[WB_MAX_N], _rank_uf[WB_MAX_N];

static int _find(int x) {
    if (_parent[x] != x) _parent[x] = _find(_parent[x]);
    return _parent[x];
}

static void _union(int x, int y) {
    int px = _find(x), py = _find(y);
    if (px == py) return;
    if (_rank_uf[px] < _rank_uf[py]) { int t=px; px=py; py=t; }
    _parent[py] = px;
    if (_rank_uf[px] == _rank_uf[py]) _rank_uf[px]++;
}

int greedy_kruskal(int adj[][WB_MAX_N], int n) {
    _Edge edges[WB_MAX_N * WB_MAX_N];
    int ne = 0;
    for (int u = 0; u < n; ++u)
        for (int v = u+1; v < n; ++v)
            if (adj[u][v] > 0)
                edges[ne++] = (_Edge){ u, v, adj[u][v] };

    qsort(edges, (size_t)ne, sizeof(_Edge), _cmp_edge);

    for (int i = 0; i < n; ++i) { _parent[i]=i; _rank_uf[i]=0; }

    int total = 0, picked = 0;
    for (int i = 0; i < ne && picked < n-1; ++i) {
        if (_find(edges[i].u) != _find(edges[i].v)) {
            _union(edges[i].u, edges[i].v);
            total += edges[i].w;
            picked++;
        }
    }
    return total;
}

/* =========================================================================
 * DYNAMIC PROGRAMMING (ADDITIONAL)
 * ========================================================================= */

int dp_matrix_chain(int dims[], int n) {
    int m[WB_MAX_N+1][WB_MAX_N+1];
    memset(m, 0, sizeof(m));

    for (int len = 2; len <= n; ++len) {
        for (int i = 1; i <= n - len + 1; ++i) {
            int j = i + len - 1;
            m[i][j] = WB_INF;
            for (int k = i; k < j; ++k) {
                int cost = m[i][k] + m[k+1][j] + dims[i-1] * dims[k] * dims[j];
                if (cost < m[i][j]) m[i][j] = cost;
            }
        }
    }
    return m[1][n];
}

int dp_lcs(const char *X, const char *Y, char result[], int max_result) {
    int m = (int)strlen(X);
    int n = (int)strlen(Y);
    static int dp[WB_MAX_STR+1][WB_MAX_STR+1];
    if (m > WB_MAX_STR) m = WB_MAX_STR;
    if (n > WB_MAX_STR) n = WB_MAX_STR;

    for (int i = 0; i <= m; ++i)
        for (int j = 0; j <= n; ++j)
            dp[i][j] = 0;

    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            if (X[i-1] == Y[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = wb_max2(dp[i-1][j], dp[i][j-1]);

    int len = dp[m][n];
    if (result && max_result > 0) {
        int idx = wb_min2(len, max_result - 1);
        result[idx] = '\0';
        int i = m, j = n;
        while (i > 0 && j > 0 && idx > 0) {
            if (X[i-1] == Y[j-1]) {
                result[--idx] = X[i-1];
                i--; j--;
            } else if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else {
                j--;
            }
        }
    }
    return len;
}

int dp_optimal_bst(double p[], double q[], int n) {
    static double e[WB_MAX_N+2][WB_MAX_N+1];
    static double w[WB_MAX_N+2][WB_MAX_N+1];

    if (n <= 0) return 0;
    if (n > WB_MAX_N) n = WB_MAX_N;

    for (int i = 1; i <= n+1; ++i) {
        e[i][i-1] = q[i-1];
        w[i][i-1] = q[i-1];
    }

    for (int len = 1; len <= n; ++len) {
        for (int i = 1; i <= n - len + 1; ++i) {
            int j = i + len - 1;
            e[i][j] = 1e18;
            w[i][j] = w[i][j-1] + p[j-1] + q[j];
            for (int r = i; r <= j; ++r) {
                double t = e[i][r-1] + e[r+1][j] + w[i][j];
                if (t < e[i][j]) e[i][j] = t;
            }
        }
    }
    return (int)(e[1][n] * 1000.0);
}

int dp_floyd_warshall(int adj[][WB_MAX_N], int n, int dist[][WB_MAX_N]) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            if (i == j)             dist[i][j] = 0;
            else if (adj[i][j] > 0) dist[i][j] = adj[i][j];
            else                    dist[i][j] = WB_INF;
        }

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][k] < WB_INF && dist[k][j] < WB_INF)
                    if (dist[i][k] + dist[k][j] < dist[i][j])
                        dist[i][j] = dist[i][k] + dist[k][j];

    for (int i = 0; i < n; ++i)
        if (dist[i][i] < 0) return 1;
    return 0;
}

#define TSP_DP_MAX 15

int dp_tsp(int adj[][WB_MAX_N], int n) {
    if (n <= 1) return 0;
    if (n > TSP_DP_MAX) return -1;

    int states = 1 << n;
    int (*dp)[TSP_DP_MAX+1] = calloc((size_t)states, sizeof(*dp));
    if (!dp) return -1;

    for (int mask = 0; mask < states; ++mask)
        for (int i = 0; i < n; ++i)
            dp[mask][i] = WB_INF;

    dp[1][0] = 0;

    for (int mask = 1; mask < states; ++mask) {
        if (!(mask & 1)) continue;
        for (int u = 0; u < n; ++u) {
            if (!(mask & (1 << u))) continue;
            if (dp[mask][u] == WB_INF) continue;
            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;
                if (adj[u][v] <= 0) continue;
                int nmask = mask | (1 << v);
                int nc = dp[mask][u] + adj[u][v];
                if (nc < dp[nmask][v]) dp[nmask][v] = nc;
            }
        }
    }

    int full = states - 1;
    int best = WB_INF;
    for (int u = 1; u < n; ++u) {
        if (dp[full][u] == WB_INF || adj[u][0] <= 0) continue;
        int c = dp[full][u] + adj[u][0];
        if (c < best) best = c;
    }

    free(dp);
    return (best == WB_INF) ? -1 : best;
}

/* =========================================================================
 * BACKTRACKING
 * ========================================================================= */

static int _nq_col[WB_MAX_N];
static int _nq_used_col[WB_MAX_N];
static int _nq_diag1[WB_MAX_N*2], _nq_diag2[WB_MAX_N*2];
static int _nq_n, _nq_count;
static int (*_nq_sols)[WB_MAX_N];

static void _nq_place(int row) {
    if (_nq_count >= 16) return;
    if (row == _nq_n) {
        for (int i = 0; i < _nq_n; ++i) _nq_sols[_nq_count][i] = _nq_col[i];
        _nq_count++;
        return;
    }
    for (int col = 0; col < _nq_n; ++col) {
        int d1 = row - col + _nq_n - 1;
        int d2 = row + col;
        if (_nq_used_col[col] || _nq_diag1[d1] || _nq_diag2[d2]) continue;
        _nq_col[row] = col;
        _nq_used_col[col] = _nq_diag1[d1] = _nq_diag2[d2] = 1;
        _nq_place(row + 1);
        _nq_used_col[col] = _nq_diag1[d1] = _nq_diag2[d2] = 0;
    }
}

int bt_n_queens(int n, int solutions[][WB_MAX_N]) {
    if (n <= 0 || n > WB_MAX_N) return 0;
    _nq_n = n; _nq_count = 0; _nq_sols = solutions;
    memset(_nq_used_col, 0, sizeof(_nq_used_col));
    memset(_nq_diag1,    0, sizeof(_nq_diag1));
    memset(_nq_diag2,    0, sizeof(_nq_diag2));
    _nq_place(0);
    return _nq_count;
}

static int _ss_arr[WB_MAX_N], _ss_n, _ss_target, _ss_count;
static int _ss_cur[WB_MAX_N];
static int (*_ss_sols)[WB_MAX_N];

static void _ss_search(int idx, int cur_sum) {
    if (_ss_count >= 64) return;
    if (cur_sum == _ss_target) {
        memcpy(_ss_sols[_ss_count], _ss_cur, (size_t)_ss_n * sizeof(int));
        _ss_count++;
        return;
    }
    if (idx >= _ss_n) return;

    if (cur_sum + _ss_arr[idx] <= _ss_target) {
        _ss_cur[idx] = 1;
        _ss_search(idx + 1, cur_sum + _ss_arr[idx]);
        _ss_cur[idx] = 0;
    }
    _ss_cur[idx] = 0;
    _ss_search(idx + 1, cur_sum);
}

int bt_sum_of_subsets(int arr[], int n, int target, int result_sets[][WB_MAX_N]) {
    if (n <= 0 || n > WB_MAX_N) return 0;
    _ss_n = n; _ss_target = target; _ss_count = 0; _ss_sols = result_sets;
    for (int i = 0; i < n; ++i) { _ss_arr[i] = arr[i]; _ss_cur[i] = 0; }
    _ss_search(0, 0);
    return _ss_count;
}

static int _bk_weights[WB_MAX_N], _bk_values[WB_MAX_N];
static int _bk_n, _bk_cap, _bk_best_val;
static int _bk_best_sol[WB_MAX_N], _bk_cur_sol[WB_MAX_N];

static double _bk_bound(int idx, int rem_cap, int cur_val) {
    double val = (double)cur_val;
    int cap = rem_cap;
    for (int i = idx; i < _bk_n && cap > 0; ++i) {
        if (_bk_weights[i] <= cap) {
            val += _bk_values[i]; cap -= _bk_weights[i];
        } else {
            val += (double)_bk_values[i] * cap / _bk_weights[i];
            cap = 0;
        }
    }
    return val;
}

typedef struct { int value, weight, idx; } _VW;
static _VW _bk_vw[WB_MAX_N];

static int _cmp_vw(const void *a, const void *b) {
    const _VW *x = (const _VW *)a;
    const _VW *y = (const _VW *)b;
    double ra = (x->weight > 0) ? (double)x->value / x->weight : 0.0;
    double rb = (y->weight > 0) ? (double)y->value / y->weight : 0.0;
    if (ra < rb) return 1;
    if (ra > rb) return -1;
    return 0;
}

static void _bk_search(int idx, int rem_cap, int cur_val) {
    if (idx == _bk_n || rem_cap == 0) {
        if (cur_val > _bk_best_val) {
            _bk_best_val = cur_val;
            memcpy(_bk_best_sol, _bk_cur_sol, (size_t)_bk_n * sizeof(int));
        }
        return;
    }
    if (_bk_bound(idx, rem_cap, cur_val) <= (double)_bk_best_val) return;

    if (_bk_weights[idx] <= rem_cap) {
        _bk_cur_sol[idx] = 1;
        _bk_search(idx + 1, rem_cap - _bk_weights[idx], cur_val + _bk_values[idx]);
    }
    _bk_cur_sol[idx] = 0;
    _bk_search(idx + 1, rem_cap, cur_val);
}

int bt_knapsack(int weights[], int values[], int n, int capacity, int solution[]) {
    if (n <= 0 || n > WB_MAX_N) return 0;
    _bk_n = n; _bk_cap = capacity; _bk_best_val = 0;
    memset(_bk_best_sol, 0, sizeof(_bk_best_sol));
    memset(_bk_cur_sol,  0, sizeof(_bk_cur_sol));

    for (int i = 0; i < n; ++i) { _bk_vw[i].value=values[i]; _bk_vw[i].weight=weights[i]; _bk_vw[i].idx=i; }
    qsort(_bk_vw, (size_t)n, sizeof(_VW), _cmp_vw);
    for (int i = 0; i < n; ++i) { _bk_weights[i]=_bk_vw[i].weight; _bk_values[i]=_bk_vw[i].value; }

    _bk_search(0, capacity, 0);

    if (solution) {
        int tmp_sol[WB_MAX_N] = {0};
        for (int i = 0; i < n; ++i) tmp_sol[_bk_vw[i].idx] = _bk_best_sol[i];
        memcpy(solution, tmp_sol, (size_t)n * sizeof(int));
    }
    return _bk_best_val;
}

/* =========================================================================
 * BRANCH AND BOUND — TSP (FIFO, LIFO, Least-Cost)
 * ========================================================================= */

typedef struct {
    int path[WB_MAX_N];
    int path_len;
    int cost;
    int lb;
} _BnbNode;

static int _bnb_lb(int adj[][WB_MAX_N], int n, _BnbNode *node) {
    int visited[WB_MAX_N] = {0};
    for (int i = 0; i < node->path_len; ++i) visited[node->path[i]] = 1;

    int lb = node->cost;
    int cur = node->path[node->path_len - 1];

    int min_out = WB_INF;
    for (int v = 0; v < n; ++v) {
        if (node->path_len < n) {
            if (!visited[v] && adj[cur][v] > 0 && adj[cur][v] < min_out)
                min_out = adj[cur][v];
        } else {
            if (v == 0 && adj[cur][0] > 0) min_out = adj[cur][0];
        }
    }
    if (min_out < WB_INF) lb += min_out;

    for (int u = 0; u < n; ++u) {
        if (visited[u] || u == cur) continue;
        int me = WB_INF;
        for (int v = 0; v < n; ++v) {
            if (v == u) continue;
            if (adj[u][v] > 0 && adj[u][v] < me) me = adj[u][v];
        }
        if (me < WB_INF) lb += me;
    }
    return lb;
}

#define BNB_QUEUE_MAX 32768

int bnb_fifo_tsp(int adj[][WB_MAX_N], int n) {
    if (n <= 1) return 0;
    _BnbNode *queue = malloc(BNB_QUEUE_MAX * sizeof(_BnbNode));
    if (!queue) return -1;

    int head = 0, tail = 0;
    int best = WB_INF;

    _BnbNode root;
    root.path[0] = 0; root.path_len = 1; root.cost = 0;
    root.lb = _bnb_lb(adj, n, &root);
    queue[tail++] = root;

    while (head < tail) {
        _BnbNode cur = queue[head++];
        if (tail >= BNB_QUEUE_MAX) break;
        if (cur.lb >= best) continue;

        int last = cur.path[cur.path_len - 1];
        if (cur.path_len == n) {
            if (adj[last][0] > 0 && cur.cost + adj[last][0] < best)
                best = cur.cost + adj[last][0];
            continue;
        }

        int visited[WB_MAX_N] = {0};
        for (int i = 0; i < cur.path_len; ++i) visited[cur.path[i]] = 1;

        for (int v = 0; v < n; ++v) {
            if (visited[v] || adj[last][v] <= 0) continue;
            if (tail >= BNB_QUEUE_MAX) break;
            _BnbNode child = cur;
            child.path[child.path_len++] = v;
            child.cost += adj[last][v];
            child.lb = _bnb_lb(adj, n, &child);
            if (child.lb < best) queue[tail++] = child;
        }
    }
    free(queue);
    return (best == WB_INF) ? -1 : best;
}

int bnb_lifo_tsp(int adj[][WB_MAX_N], int n) {
    if (n <= 1) return 0;
    _BnbNode *stack = malloc(BNB_QUEUE_MAX * sizeof(_BnbNode));
    if (!stack) return -1;

    int top = 0;
    int best = WB_INF;

    _BnbNode root;
    root.path[0] = 0; root.path_len = 1; root.cost = 0;
    root.lb = _bnb_lb(adj, n, &root);
    stack[top++] = root;

    while (top > 0) {
        _BnbNode cur = stack[--top];
        if (cur.lb >= best) continue;

        int last = cur.path[cur.path_len - 1];
        if (cur.path_len == n) {
            if (adj[last][0] > 0 && cur.cost + adj[last][0] < best)
                best = cur.cost + adj[last][0];
            continue;
        }

        int visited[WB_MAX_N] = {0};
        for (int i = 0; i < cur.path_len; ++i) visited[cur.path[i]] = 1;

        for (int v = n - 1; v >= 0; --v) {
            if (visited[v] || adj[last][v] <= 0) continue;
            if (top >= BNB_QUEUE_MAX - 1) break;
            _BnbNode child = cur;
            child.path[child.path_len++] = v;
            child.cost += adj[last][v];
            child.lb = _bnb_lb(adj, n, &child);
            if (child.lb < best) stack[top++] = child;
        }
    }
    free(stack);
    return (best == WB_INF) ? -1 : best;
}

static _BnbNode _pq_heap[BNB_QUEUE_MAX];
static int      _pq_sz;

static void _pq_push(_BnbNode node) {
    if (_pq_sz >= BNB_QUEUE_MAX) return;
    _pq_heap[_pq_sz] = node;
    int i = _pq_sz++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (_pq_heap[p].lb <= _pq_heap[i].lb) break;
        _BnbNode t = _pq_heap[p]; _pq_heap[p] = _pq_heap[i]; _pq_heap[i] = t;
        i = p;
    }
}

static _BnbNode _pq_pop(void) {
    _BnbNode top = _pq_heap[0];
    _pq_heap[0] = _pq_heap[--_pq_sz];
    int i = 0;
    while (1) {
        int s = i, l = 2*i+1, r = 2*i+2;
        if (l < _pq_sz && _pq_heap[l].lb < _pq_heap[s].lb) s = l;
        if (r < _pq_sz && _pq_heap[r].lb < _pq_heap[s].lb) s = r;
        if (s == i) break;
        _BnbNode t = _pq_heap[s]; _pq_heap[s] = _pq_heap[i]; _pq_heap[i] = t;
        i = s;
    }
    return top;
}

int bnb_leastcost_tsp(int adj[][WB_MAX_N], int n) {
    if (n <= 1) return 0;
    _pq_sz = 0;
    int best = WB_INF;

    _BnbNode root;
    root.path[0] = 0; root.path_len = 1; root.cost = 0;
    root.lb = _bnb_lb(adj, n, &root);
    _pq_push(root);

    while (_pq_sz > 0) {
        _BnbNode cur = _pq_pop();
        if (cur.lb >= best) continue;

        int last = cur.path[cur.path_len - 1];
        if (cur.path_len == n) {
            if (adj[last][0] > 0 && cur.cost + adj[last][0] < best)
                best = cur.cost + adj[last][0];
            continue;
        }

        int visited[WB_MAX_N] = {0};
        for (int i = 0; i < cur.path_len; ++i) visited[cur.path[i]] = 1;

        for (int v = 0; v < n; ++v) {
            if (visited[v] || adj[last][v] <= 0) continue;
            if (_pq_sz >= BNB_QUEUE_MAX - n) break;
            _BnbNode child = cur;
            child.path[child.path_len++] = v;
            child.cost += adj[last][v];
            child.lb = _bnb_lb(adj, n, &child);
            if (child.lb < best) _pq_push(child);
        }
    }
    return (best == WB_INF) ? -1 : best;
}

/* =========================================================================
 * FLOW & MATCHING
 * ========================================================================= */

int flow_ford_fulkerson(int cap[][WB_MAX_N], int n, int source, int sink) {
    if (n <= 0 || n > WB_MAX_N || source < 0 || source >= n || sink < 0 || sink >= n) return 0;
    int res[WB_MAX_N][WB_MAX_N];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            res[i][j] = cap[i][j];

    int max_flow = 0;
    int parent[WB_MAX_N], queue[WB_MAX_N], visited[WB_MAX_N];

    while (1) {
        memset(parent,  -1, sizeof(int) * (size_t)n);
        memset(visited,  0, sizeof(int) * (size_t)n);
        int qh = 0, qt = 0;
        queue[qt++] = source;
        visited[source] = 1;

        while (qh < qt && !visited[sink]) {
            int u = queue[qh++];
            for (int v = 0; v < n; ++v) {
                if (!visited[v] && res[u][v] > 0) {
                    visited[v] = 1;
                    parent[v] = u;
                    queue[qt++] = v;
                }
            }
        }
        if (!visited[sink]) break;

        int flow = WB_INF;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            if (res[u][v] < flow) flow = res[u][v];
        }
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            res[u][v] -= flow;
            res[v][u] += flow;
        }
        max_flow += flow;
    }
    return max_flow;
}

static int _bi_match_l[WB_MAX_N], _bi_match_r[WB_MAX_N], _bi_visited[WB_MAX_N];
static int (*_bi_adj)[WB_MAX_N];
static int _bi_left_n, _bi_right_n;

static int _bi_dfs(int u) {
    for (int v = 0; v < _bi_right_n; ++v) {
        if (_bi_adj[u][v] && !_bi_visited[v]) {
            _bi_visited[v] = 1;
            if (_bi_match_r[v] == -1 || _bi_dfs(_bi_match_r[v])) {
                _bi_match_l[u] = v;
                _bi_match_r[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int match_bipartite(int biadj[][WB_MAX_N], int left_n, int right_n) {
    if (left_n <= 0 || right_n <= 0 || left_n > WB_MAX_N || right_n > WB_MAX_N) return 0;
    _bi_adj = biadj; _bi_left_n = left_n; _bi_right_n = right_n;
    memset(_bi_match_l, -1, (size_t)left_n  * sizeof(int));
    memset(_bi_match_r, -1, (size_t)right_n * sizeof(int));

    int matching = 0;
    for (int u = 0; u < left_n; ++u) {
        memset(_bi_visited, 0, (size_t)right_n * sizeof(int));
        if (_bi_dfs(u)) matching++;
    }
    return matching;
}

/* =========================================================================
 * NUMBER THEORY — Chinese Remainder Theorem
 * ========================================================================= */

static long long _gcd_ext(long long a, long long b, long long *x, long long *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    long long x1, y1;
    long long g = _gcd_ext(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

static long long _mod_inv(long long a, long long m) {
    long long x, y;
    long long g = _gcd_ext(a % m, m, &x, &y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

long long nt_chinese_remainder(long long remainders[], long long moduli[], int n) {
    if (n <= 0) return -1;
    long long r = remainders[0] % moduli[0];
    long long m = moduli[0];

    for (int i = 1; i < n; ++i) {
        long long r2 = remainders[i] % moduli[i];
        long long m2 = moduli[i];

        long long x, y;
        long long g = _gcd_ext(m, m2, &x, &y);
        if ((r2 - r) % g != 0) return -1;

        long long lcm = m / g * m2;
        long long diff = ((r2 - r) / g % (m2 / g) + m2 / g) % (m2 / g);
        long long inv = _mod_inv((m / g) % (m2 / g), m2 / g);
        if (inv < 0) return -1;
        r = (r + m * ((diff * inv) % (m2 / g))) % lcm;
        if (r < 0) r += lcm;
        m = lcm;
    }
    return r;
}

/* =========================================================================
 * STRING MATCHING (ADDITIONAL)
 * ========================================================================= */

#define RK_BASE 31LL
#define RK_MOD  1000000007LL

WBSearchResult sm_rabin_karp(const char *text, const char *pattern) {
    WBSearchResult res = { .match_count = 0, .hash_comparisons = 0 };
    if (!text || !pattern) return res;

    int tlen = (int)strlen(text);
    int plen = (int)strlen(pattern);
    if (plen == 0 || plen > tlen) return res;

    long long ph = 0, hp = 1;
    for (int i = 0; i < plen; ++i) {
        ph = (ph * RK_BASE + (unsigned char)pattern[i]) % RK_MOD;
        if (i < plen - 1) hp = (hp * RK_BASE) % RK_MOD;
    }

    long long wh = 0;
    for (int i = 0; i < plen; ++i)
        wh = (wh * RK_BASE + (unsigned char)text[i]) % RK_MOD;

    for (int i = 0; i <= tlen - plen; ++i) {
        if (wh == ph) {
            res.hash_comparisons++;
            if (strncmp(text + i, pattern, (size_t)plen) == 0) {
                if (res.match_count < WB_MAX_STR)
                    res.match_indices[res.match_count] = i;
                res.match_count++;
            }
        }
        if (i < tlen - plen) {
            wh = (wh - (unsigned char)text[i] * hp % RK_MOD + RK_MOD) % RK_MOD;
            wh = (wh * RK_BASE + (unsigned char)text[i + plen]) % RK_MOD;
        }
    }
    return res;
}

WBSearchResult sm_finite_automaton(const char *text, const char *pattern) {
    WBSearchResult res = { .match_count = 0, .hash_comparisons = 0 };
    if (!text || !pattern) return res;

    int tlen = (int)strlen(text);
    int plen = (int)strlen(pattern);
    if (plen == 0) return res;

    int (*delta)[256] = malloc((size_t)(plen + 1) * sizeof(*delta));
    if (!delta) return res;

    for (int q = 0; q <= plen; ++q) {
        for (int c = 0; c < 256; ++c) {
            int k = wb_min2(plen, q + 1);
            while (k > 0) {
                int match = 1;
                if (k == 1) {
                    if ((unsigned char)pattern[0] != (unsigned char)c) match = 0;
                } else {
                    if ((unsigned char)pattern[k-1] != (unsigned char)c) {
                        k--; continue;
                    }
                    for (int i = 0; i < k - 1 && match; ++i) {
                        int qi = q - (k - 1) + i;
                        if (qi < 0 || (unsigned char)pattern[i] != (unsigned char)pattern[qi])
                            match = 0;
                    }
                }
                if (match) break;
                k--;
            }
            delta[q][c] = k;
        }
    }

    int q = 0;
    for (int i = 0; i < tlen; ++i) {
        q = delta[q][(unsigned char)text[i]];
        if (q == plen) {
            if (res.match_count < WB_MAX_STR)
                res.match_indices[res.match_count] = i - plen + 1;
            res.match_count++;
        }
    }

    free(delta);
    return res;
}

/* =========================================================================
 * WORKBENCH DEMONSTRATION SUITE
 * ========================================================================= */

static void _wb_separator(void) {
    printf("\n------------------------------------------------------------\n");
}

static void _demo_dc_max_subarray(void) {
    int arr[] = { 12, -8, 15, -4, 25, -10, 18, -3 };
    int n = 8, l, r;
    int max_s = dc_max_subarray(arr, n, &l, &r);
    printf("\n[D&C] Maximum Subarray — Peak Reading Velocity Periods\n");
    printf("  Array : [12, -8, 15, -4, 25, -10, 18, -3]\n");
    printf("  Peak Net Reading Gain: %d (Window: [%d..%d])\n", max_s, l, r);
}

static void _demo_dc_fast_power(void) {
    long long base = 7; int exp = 13; long long mod = 1000000007LL;
    long long ans = dc_fast_power(base, exp, mod);
    printf("\n[D&C] Fast Power — Digital Rights Security Hash Token\n");
    printf("  %lld^%d mod %lld = %lld\n", base, exp, mod, ans);
}

static void _demo_dc_celebrity(void) {
    /* Paper 2 is cited by all other papers, but cites none itself */
    int knows[WB_MAX_N][WB_MAX_N] = {
        {0, 0, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0},
        {0, 1, 1, 0}
    };
    int c = dc_celebrity(knows, 4);
    printf("\n[D&C] Celebrity Identification — Foundational Citation Paper\n");
    printf("  Foundational Paper Index: %d\n", c);
}

static void _demo_dc_matrix(void) {
    int A[WB_MAX_N][WB_MAX_N] = {{1, 2}, {3, 4}};
    int B[WB_MAX_N][WB_MAX_N] = {{5, 6}, {7, 8}};
    int C1[WB_MAX_N][WB_MAX_N], C2[WB_MAX_N][WB_MAX_N];
    dc_matrix_multiply_classical(A, B, C1, 2);
    dc_matrix_multiply_strassen(A, B, C2, 2);
    printf("\n[D&C] Matrix Multiply — Keyword Co-occurrence Propagation\n");
    printf("  Classical: [%d %d | %d %d]  Strassen: [%d %d | %d %d]\n",
           C1[0][0], C1[0][1], C1[1][0], C1[1][1],
           C2[0][0], C2[0][1], C2[1][0], C2[1][1]);
}

static void _demo_greedy_activity(void) {
    Activity acts[] = {
        {1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9},
        {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}
    };
    int sel[11];
    int count = greedy_activity_selection(acts, 11, sel);
    printf("\n[Greedy] Activity Selection — Reserved Study Booth Booking\n");
    printf("  Max Non-overlapping Study Sessions: %d  (Indices: ", count);
    for (int i = 0; i < count; ++i) printf("%d ", sel[i]);
    printf(")\n");
}

static void _demo_greedy_partition(void) {
    Activity acts[] = {
        {1, 4}, {1, 5}, {2, 8}, {3, 7}, {4, 9}, {5, 10}
    };
    int assign[6];
    int rooms = greedy_interval_partitioning(acts, 6, assign);
    printf("\n[Greedy] Interval Partitioning — Minimum Study Desks Needed\n");
    printf("  Total Reading Desks Needed: %d\n", rooms);
    for (int i = 0; i < 6; ++i) {
        printf("    Student Session %d [%d-%d] -> Desk %d\n", i, acts[i].start, acts[i].finish, assign[i]);
    }
}

static void _demo_greedy_huffman(void) {
    int freq[HUF_MAX] = {0};
    freq['A'] = 45; freq['E'] = 30; freq['I'] = 20;
    freq['O'] = 15; freq['U'] = 5;
    char codes[HUF_MAX][WB_MAX_N];
    greedy_huffman_codes(freq, HUF_MAX, codes);
    printf("\n[Greedy] Huffman Codes — Digital eBook Metadata Compression\n");
    char syms[] = {'A', 'E', 'I', 'O', 'U'};
    for (int i = 0; i < 5; ++i) {
        char s = syms[i];
        printf("    Symbol '%c' (freq=%2d) => Code: %s\n", s, freq[(unsigned char)s], codes[(unsigned char)s]);
    }
}

static void _demo_greedy_prim_kruskal(void) {
    int adj[WB_MAX_N][WB_MAX_N] = {0};
    adj[0][1]=4; adj[1][0]=4;
    adj[0][2]=2; adj[2][0]=2;
    adj[1][2]=1; adj[2][1]=1;
    adj[1][3]=5; adj[3][1]=5;
    adj[2][3]=8; adj[3][2]=8;
    adj[2][4]=10;adj[4][2]=10;
    adj[3][4]=2; adj[4][3]=2;
    adj[3][5]=6; adj[5][3]=6;
    adj[4][5]=3; adj[5][4]=3;

    int p = greedy_prim(adj, 6);
    int k = greedy_kruskal(adj, 6);
    printf("\n[Greedy] Prim & Kruskal MST — Inter-Library Fiber Backbone\n");
    printf("  Prim MST Weight   : %d\n", p);
    printf("  Kruskal MST Weight: %d\n", k);
}

static void _demo_dp_matrix_chain(void) {
    int dims[] = {10, 20, 30, 40, 30};
    int cost = dp_matrix_chain(dims, 4);
    printf("\n[DP] Matrix Chain — Search Query Join Optimisation\n");
    printf("  Minimum Operations Cost: %d\n", cost);
}

static void _demo_dp_lcs(void) {
    const char *doc1 = "ALGORITHM_DESIGN_MANUAL";
    const char *doc2 = "ALGORITHM_DATABASE_MODEL";
    char lcs_str[WB_MAX_STR];
    int len = dp_lcs(doc1, doc2, lcs_str, WB_MAX_STR);
    printf("\n[DP] Longest Common Subsequence — Document Plagiarism / Similarity\n");
    printf("  Doc 1: \"%s\"\n", doc1);
    printf("  Doc 2: \"%s\"\n", doc2);
    printf("  LCS Length: %d | Subsequence: \"%s\"\n", len, lcs_str);
}

static void _demo_dp_obst(void) {
    double p[] = {0.15, 0.10, 0.05, 0.10, 0.20};
    double q[] = {0.05, 0.10, 0.05, 0.05, 0.05, 0.10};
    int cost = dp_optimal_bst(p, q, 5);
    printf("\n[DP] Optimal BST — Keyword Search Frequency Tree\n");
    printf("  Expected Access Cost x1000: %d\n", cost);
}

static void _demo_dp_floyd(void) {
    int adj[WB_MAX_N][WB_MAX_N] = {0};
    adj[0][1]=5; adj[0][3]=10;
    adj[1][2]=3;
    adj[2][3]=1;
    int dist[WB_MAX_N][WB_MAX_N];
    int neg = dp_floyd_warshall(adj, 4, dist);
    printf("\n[DP] Floyd-Warshall — All-Pairs Inter-Branch Distance Matrix\n");
    printf("  Negative Cycle: %s\n", neg ? "YES" : "NO");
    printf("  Distances from Central Hub (0): ");
    for (int j = 0; j < 4; ++j) printf("0->%d=%d ", j, dist[0][j]);
    printf("\n");
}

static void _demo_dp_tsp(void) {
    int adj[WB_MAX_N][WB_MAX_N] = {0};
    int n = 4;
    adj[0][1]=10; adj[0][2]=15; adj[0][3]=20;
    adj[1][0]=10; adj[1][2]=35; adj[1][3]=25;
    adj[2][0]=15; adj[2][1]=35; adj[2][3]=30;
    adj[3][0]=20; adj[3][1]=25; adj[3][2]=30;
    int tour = dp_tsp(adj, n);
    printf("\n[DP] TSP (Held-Karp) — Book Return Mobile Van Tour\n");
    printf("  Minimum Tour Cost across %d Library Branches: %d\n", n, tour);
}

static void _demo_bt_nqueens(void) {
    int sols[16][WB_MAX_N];
    int count = bt_n_queens(5, sols);
    printf("\n[Backtracking] N-Queens — Quiet Study Desk Arrangement (n=5)\n");
    printf("  Valid Conflict-Free Arrangements: %d\n", count);
    if (count > 0) {
        printf("  Arrangement 1 (Col per Row): ");
        for (int i = 0; i < 5; ++i) printf("%d ", sols[0][i]);
        printf("\n");
    }
}

static void _demo_bt_subsets(void) {
    int arr[] = {3, 5, 8, 12, 15};
    int res[64][WB_MAX_N];
    int count = bt_sum_of_subsets(arr, 5, 20, res);
    printf("\n[Backtracking] Sum of Subsets — Syllabus Page/Credit Target (Target=20)\n");
    printf("  Matching Combinations: %d\n", count);
    for (int s = 0; s < count; ++s) {
        printf("    Combination %d: { ", s + 1);
        for (int i = 0; i < 5; ++i) {
            if (res[s][i]) printf("%d ", arr[i]);
        }
        printf("}\n");
    }
}

static void _demo_bt_knapsack(void) {
    int w[] = {2, 3, 4, 5};
    int v[] = {3, 4, 5, 6};
    int sol[4] = {0};
    int max_val = bt_knapsack(w, v, 4, 8, sol);
    printf("\n[Backtracking] Knapsack with Upper Bound Pruning — Reader Backpack\n");
    printf("  Optimal Value: %d (Chosen items: ", max_val);
    for (int i = 0; i < 4; ++i) {
        if (sol[i]) printf("[%d: w=%d, v=%d] ", i + 1, w[i], v[i]);
    }
    printf(")\n");
}

static void _demo_bnb_tsp(void) {
    int adj[WB_MAX_N][WB_MAX_N] = {0};
    int n = 4;
    adj[0][1]=10; adj[0][2]=15; adj[0][3]=20;
    adj[1][0]=10; adj[1][2]=35; adj[1][3]=25;
    adj[2][0]=15; adj[2][1]=35; adj[2][3]=30;
    adj[3][0]=20; adj[3][1]=25; adj[3][2]=30;

    int f = bnb_fifo_tsp(adj, n);
    int l = bnb_lifo_tsp(adj, n);
    int c = bnb_leastcost_tsp(adj, n);
    printf("\n[Branch and Bound] TSP Strategies — Branch Book Delivery Tour\n");
    printf("  FIFO Strategy Cost      : %d\n", f);
    printf("  LIFO Strategy Cost      : %d\n", l);
    printf("  Least-Cost Strategy Cost: %d\n", c);
}

static void _demo_flow(void) {
    int cap[WB_MAX_N][WB_MAX_N] = {0};
    cap[0][1]=16; cap[0][2]=13;
    cap[1][2]=10; cap[1][3]=12;
    cap[2][1]=4;  cap[2][4]=14;
    cap[3][2]=9;  cap[3][5]=20;
    cap[4][3]=7;  cap[4][5]=4;
    int flow = flow_ford_fulkerson(cap, 6, 0, 5);

    int biadj[WB_MAX_N][WB_MAX_N] = {0};
    biadj[0][0]=1; biadj[0][1]=1;
    biadj[1][1]=1;
    biadj[2][0]=1; biadj[2][2]=1;
    int match = match_bipartite(biadj, 3, 3);

    printf("\n[Flow & Matching] Inter-Branch Book Transfer & Desk Reservation\n");
    printf("  Max Book Transfer Flow (Ford-Fulkerson): %d volumes/day\n", flow);
    printf("  Max Bipartite Matching (Students to Cubicles): %d pairs\n", match);
}

static void _demo_crt(void) {
    long long rem[] = {2, 3, 2};
    long long mod[] = {3, 5, 7};
    long long x = nt_chinese_remainder(rem, mod, 3);
    printf("\n[Number Theory] Chinese Remainder Theorem — Distributed Catalog Counter\n");
    printf("  x = 2 (mod 3), 3 (mod 5), 2 (mod 7)\n");
    printf("  Reconstructed Global Synchronized Counter: %lld\n", x);
}

static void _demo_string(void) {
    const char *text = "DATA_STRUCTURES_AND_ALGORITHMS_IN_DIGITAL_LIBRARIES";
    const char *pat  = "ALGORITHM";
    WBSearchResult r1 = sm_rabin_karp(text, pat);
    WBSearchResult r2 = sm_finite_automaton(text, pat);
    printf("\n[String Matching] Rabin-Karp & Finite Automaton\n");
    printf("  Text   : \"%s\"\n", text);
    printf("  Pattern: \"%s\"\n", pat);
    printf("  Rabin-Karp Match Count: %d | Hash Checks: %d\n", r1.match_count, r1.hash_comparisons);
    printf("  Finite Automaton Match Count: %d\n", r2.match_count);
}

void workbench_menu(void) {
    int choice;
    do {
        _wb_separator();
        printf("  DAA Algorithm Workbench — Digital Library System\n");
        printf("  Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053\n");
        _wb_separator();
        printf("  Divide & Conquer\n");
        printf("   1. Max Subarray (D&C)\n");
        printf("   2. Fast Power\n");
        printf("   3. Celebrity Problem\n");
        printf("   4. Matrix Multiply (Classical & Strassen)\n");
        printf("  Greedy Methods\n");
        printf("   5. Activity Selection\n");
        printf("   6. Interval Partitioning\n");
        printf("   7. Huffman Coding\n");
        printf("   8. Prim & Kruskal MST\n");
        printf("  Dynamic Programming\n");
        printf("   9. Matrix Chain Multiplication\n");
        printf("  10. Longest Common Subsequence (LCS)\n");
        printf("  11. Optimal Binary Search Tree (OBST)\n");
        printf("  12. Floyd-Warshall All-Pairs Shortest Path\n");
        printf("  13. TSP (Held-Karp DP)\n");
        printf("  Backtracking\n");
        printf("  14. N-Queens\n");
        printf("  15. Sum of Subsets\n");
        printf("  16. Knapsack (Backtracking)\n");
        printf("  Branch and Bound\n");
        printf("  17. TSP B&B (FIFO / LIFO / Least-Cost)\n");
        printf("  Flow and Matching\n");
        printf("  18. Ford-Fulkerson & Bipartite Matching\n");
        printf("  Number Theory\n");
        printf("  19. Chinese Remainder Theorem\n");
        printf("  String Matching\n");
        printf("  20. Rabin-Karp & Finite Automaton\n");
        printf("  21. Run ALL 20 DAA Workbench Demos\n");
        printf("   0. Return to Main Menu\n");
        _wb_separator();
        printf("  Select Option [0-21]: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            break;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}

        switch (choice) {
            case  1: _demo_dc_max_subarray();     break;
            case  2: _demo_dc_fast_power();        break;
            case  3: _demo_dc_celebrity();         break;
            case  4: _demo_dc_matrix();            break;
            case  5: _demo_greedy_activity();      break;
            case  6: _demo_greedy_partition();     break;
            case  7: _demo_greedy_huffman();       break;
            case  8: _demo_greedy_prim_kruskal();  break;
            case  9: _demo_dp_matrix_chain();      break;
            case 10: _demo_dp_lcs();               break;
            case 11: _demo_dp_obst();              break;
            case 12: _demo_dp_floyd();             break;
            case 13: _demo_dp_tsp();               break;
            case 14: _demo_bt_nqueens();           break;
            case 15: _demo_bt_subsets();           break;
            case 16: _demo_bt_knapsack();          break;
            case 17: _demo_bnb_tsp();              break;
            case 18: _demo_flow();                 break;
            case 19: _demo_crt();                  break;
            case 20: _demo_string();               break;
            case 21:
                _demo_dc_max_subarray();
                _demo_dc_fast_power();
                _demo_dc_celebrity();
                _demo_dc_matrix();
                _demo_greedy_activity();
                _demo_greedy_partition();
                _demo_greedy_huffman();
                _demo_greedy_prim_kruskal();
                _demo_dp_matrix_chain();
                _demo_dp_lcs();
                _demo_dp_obst();
                _demo_dp_floyd();
                _demo_dp_tsp();
                _demo_bt_nqueens();
                _demo_bt_subsets();
                _demo_bt_knapsack();
                _demo_bnb_tsp();
                _demo_flow();
                _demo_crt();
                _demo_string();
                break;
            case  0: break;
            default: printf("  Invalid choice.\n"); break;
        }
    } while (choice != 0);
}
