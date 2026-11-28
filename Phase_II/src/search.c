/*
 * search.c — String Matching Engines (Naive, KMP, Rabin-Karp, Finite-Automaton)
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RK_BASE 256LL
#define RK_MOD  1000000007LL

/* ==========================================================================
 * 1. NAIVE STRING MATCHING — O(n * m)
 * ========================================================================== */

SearchResult search_naive(const char *text, const char *pattern) {
    SearchResult res;
    res.match_count = 0;
    res.char_comparisons = 0;
    res.hash_comparisons = 0;

    if (!text || !pattern) return res;
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0 || m > n) return res;

    for (int i = 0; i <= n - m; i++) {
        int match = 1;
        for (int j = 0; j < m; j++) {
            res.char_comparisons++;
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)pattern[j])) {
                match = 0;
                break;
            }
        }
        if (match) {
            if (res.match_count < MAX_MATCHES) {
                res.match_indices[res.match_count++] = i;
            }
        }
    }
    return res;
}

/* ==========================================================================
 * 2. KNUTH-MORRIS-PRATT (KMP) — O(n + m)
 * ========================================================================== */

static void _build_pi_table(const char *pattern, int m, int *pi, int *comps) {
    pi[0] = 0;
    int k = 0;
    for (int q = 1; q < m; q++) {
        while (k > 0) {
            (*comps)++;
            if (tolower((unsigned char)pattern[k]) == tolower((unsigned char)pattern[q])) break;
            k = pi[k - 1];
        }
        (*comps)++;
        if (tolower((unsigned char)pattern[k]) == tolower((unsigned char)pattern[q])) {
            k++;
        }
        pi[q] = k;
    }
}

SearchResult search_kmp(const char *text, const char *pattern) {
    SearchResult res;
    res.match_count = 0;
    res.char_comparisons = 0;
    res.hash_comparisons = 0;

    if (!text || !pattern) return res;
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0 || m > n) return res;

    int *pi = malloc(sizeof(int) * (size_t)m);
    if (!pi) return res;

    _build_pi_table(pattern, m, pi, &res.char_comparisons);

    int q = 0;
    for (int i = 0; i < n; i++) {
        while (q > 0) {
            res.char_comparisons++;
            if (tolower((unsigned char)pattern[q]) == tolower((unsigned char)text[i])) break;
            q = pi[q - 1];
        }
        res.char_comparisons++;
        if (tolower((unsigned char)pattern[q]) == tolower((unsigned char)text[i])) {
            q++;
        }
        if (q == m) {
            if (res.match_count < MAX_MATCHES) {
                res.match_indices[res.match_count++] = i - m + 1;
            }
            q = pi[q - 1];
        }
    }

    free(pi);
    return res;
}

/* ==========================================================================
 * 3. RABIN-KARP ROLLING HASH — O(n + m) average
 * ========================================================================== */

SearchResult search_rabin_karp(const char *text, const char *pattern) {
    SearchResult res;
    res.match_count = 0;
    res.char_comparisons = 0;
    res.hash_comparisons = 0;

    if (!text || !pattern) return res;
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0 || m > n) return res;

    long long p_hash = 0;
    long long t_hash = 0;
    long long h = 1;

    for (int i = 0; i < m - 1; i++) {
        h = (h * RK_BASE) % RK_MOD;
    }

    for (int i = 0; i < m; i++) {
        p_hash = (p_hash * RK_BASE + tolower((unsigned char)pattern[i])) % RK_MOD;
        t_hash = (t_hash * RK_BASE + tolower((unsigned char)text[i])) % RK_MOD;
    }

    for (int i = 0; i <= n - m; i++) {
        res.hash_comparisons++;
        if (p_hash == t_hash) {
            int match = 1;
            for (int j = 0; j < m; j++) {
                res.char_comparisons++;
                if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)pattern[j])) {
                    match = 0;
                    break;
                }
            }
            if (match) {
                if (res.match_count < MAX_MATCHES) {
                    res.match_indices[res.match_count++] = i;
                }
            }
        }

        if (i < n - m) {
            long long left_val = (tolower((unsigned char)text[i]) * h) % RK_MOD;
            t_hash = (t_hash - left_val + RK_MOD) % RK_MOD;
            t_hash = (t_hash * RK_BASE + tolower((unsigned char)text[i + m])) % RK_MOD;
        }
    }

    return res;
}

/* ==========================================================================
 * 4. FINITE AUTOMATON STRING MATCHING — O(n * |Sigma|) precompute, O(n) search
 * ========================================================================== */

SearchResult search_finite_automaton(const char *text, const char *pattern) {
    SearchResult res;
    res.match_count = 0;
    res.char_comparisons = 0;
    res.hash_comparisons = 0;

    if (!text || !pattern) return res;
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0 || m > n) return res;

    /* Build transition table delta[0..m][0..255] */
    int (*delta)[256] = malloc((size_t)(m + 1) * sizeof(*delta));
    if (!delta) return res;

    for (int q = 0; q <= m; q++) {
        for (int c = 0; c < 256; c++) {
            int k = (m < q + 1) ? m : q + 1;
            while (k > 0) {
                res.char_comparisons++;
                int match = 1;
                if (k == 1) {
                    if (tolower((unsigned char)pattern[0]) != tolower((unsigned char)c)) match = 0;
                } else {
                    if (tolower((unsigned char)pattern[k - 1]) != tolower((unsigned char)c)) {
                        k--;
                        continue;
                    }
                    for (int i = 0; i < k - 1 && match; i++) {
                        int qi = q - (k - 1) + i;
                        if (qi < 0 || tolower((unsigned char)pattern[i]) != tolower((unsigned char)pattern[qi])) {
                            match = 0;
                        }
                    }
                }
                if (match) break;
                k--;
            }
            delta[q][c] = k;
        }
    }

    /* Scan text in linear time O(n) */
    int q = 0;
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)tolower((unsigned char)text[i]);
        q = delta[q][c];
        if (q == m) {
            if (res.match_count < MAX_MATCHES) {
                res.match_indices[res.match_count++] = i - m + 1;
            }
        }
    }

    free(delta);
    return res;
}
