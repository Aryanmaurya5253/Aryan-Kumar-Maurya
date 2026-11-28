/*
 * search.h — String Matching Engines (Naive, KMP, Rabin-Karp, Finite-Automaton)
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#ifndef SEARCH_H
#define SEARCH_H

#define MAX_MATCHES 128

typedef struct {
    int match_indices[MAX_MATCHES];
    int match_count;
    int char_comparisons;
    int hash_comparisons;
} SearchResult;

/* 1. Naive String Matching — O(n * m) */
SearchResult search_naive(const char *text, const char *pattern);

/* 2. Knuth-Morris-Pratt (KMP) — O(n + m) */
SearchResult search_kmp(const char *text, const char *pattern);

/* 3. Rabin-Karp Algorithm — O(n + m) average with rolling hash */
SearchResult search_rabin_karp(const char *text, const char *pattern);

/* 4. Finite Automaton String Matcher — O(n * |Sigma|) precompute, O(n) scan */
SearchResult search_finite_automaton(const char *text, const char *pattern);

#endif /* SEARCH_H */
