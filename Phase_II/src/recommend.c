/*
 * recommend.c — Reading Plan Optimizer & Book Recommendation Engine
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#include "recommend.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DP_CAPACITY 5000 /* Max reading time budget for DP table in minutes */

/* ==========================================================================
 * 0/1 KNAPSACK DYNAMIC PROGRAMMING — Exact Optimal Reading Plan
 *
 * Problem: Select a set of books to maximize total rating score subject to:
 *          total_time <= time_budget_minutes.
 *
 * State: dp[i][w] = maximum rating score (scaled by 10) using subset of first
 *                   i books with available time w.
 *
 * Recurrence:
 *   dp[i][w] = dp[i-1][w]                                    if read_time[i] > w
 *   dp[i][w] = max(dp[i-1][w], dp[i-1][w - read_time[i]] + score[i]) otherwise
 *
 * Complexity: O(n * W) time, O(n * W) space.
 * ========================================================================== */

ReadingPlanResult plan_reading_01_knapsack(const BookCatalog *cat, int time_budget_minutes) {
    ReadingPlanResult res;
    memset(&res, 0, sizeof(ReadingPlanResult));
    res.time_budget = time_budget_minutes;

    if (!cat || cat->count <= 0 || time_budget_minutes <= 0) {
        return res;
    }

    int n = cat->count;
    if (n > MAX_PLAN_BOOKS) n = MAX_PLAN_BOOKS;

    int W = time_budget_minutes;
    if (W > MAX_DP_CAPACITY) W = MAX_DP_CAPACITY;

    /* Scaled scores: rating * 10 (e.g. 4.4 -> 44) */
    int *weights = malloc(sizeof(int) * (size_t)n);
    int *values  = malloc(sizeof(int) * (size_t)n);
    if (!weights || !values) {
        free(weights); free(values);
        return res;
    }

    for (int i = 0; i < n; i++) {
        weights[i] = cat->books[i].read_time_minutes;
        if (weights[i] <= 0) weights[i] = 1; /* Defensive clamp */
        values[i]  = (int)round(cat->books[i].rating * 10.0);
    }

    /* Allocate DP table: (n + 1) x (W + 1) */
    int *dp = calloc((size_t)(n + 1) * (size_t)(W + 1), sizeof(int));
    if (!dp) {
        free(weights); free(values);
        return res;
    }

    #define DP_AT(i, w) dp[(i) * (W + 1) + (w)]

    for (int i = 1; i <= n; i++) {
        int wt = weights[i - 1];
        int val = values[i - 1];
        for (int w = 0; w <= W; w++) {
            if (wt <= w) {
                int incl = DP_AT(i - 1, w - wt) + val;
                int excl = DP_AT(i - 1, w);
                DP_AT(i, w) = (incl > excl) ? incl : excl;
            } else {
                DP_AT(i, w) = DP_AT(i - 1, w);
            }
        }
    }

    /* Backtracking to identify selected books */
    int *chosen = calloc((size_t)n, sizeof(int));
    if (chosen) {
        int curr_w = W;
        for (int i = n; i > 0; i--) {
            if (DP_AT(i, curr_w) != DP_AT(i - 1, curr_w)) {
                chosen[i - 1] = 1;
                curr_w -= weights[i - 1];
            }
        }

        for (int i = 0; i < n; i++) {
            if (chosen[i]) {
                if (res.selected_count < MAX_PLAN_BOOKS) {
                    res.selected_books[res.selected_count++] = cat->books[i];
                    res.total_time_minutes += cat->books[i].read_time_minutes;
                    res.total_rating_score += cat->books[i].rating;
                }
            } else {
                if (res.deferred_count < MAX_PLAN_BOOKS) {
                    res.deferred_books[res.deferred_count++] = cat->books[i];
                }
            }
        }
        free(chosen);
    }

    #undef DP_AT
    free(dp);
    free(weights);
    free(values);
    return res;
}

/* ==========================================================================
 * GREEDY FRACTIONAL/PRIORITY ALLOCATION
 *
 * Heuristic: Sort by efficiency ratio = (rating * 100) / read_time_minutes.
 * Greedily admit books until the budget is exhausted.
 * ========================================================================== */

typedef struct {
    Book book;
    double ratio;
    int original_index;
} _GreedyItem;

static int _cmp_greedy(const void *a, const void *b) {
    const _GreedyItem *x = (const _GreedyItem *)a;
    const _GreedyItem *y = (const _GreedyItem *)b;
    if (y->ratio > x->ratio) return 1;
    if (y->ratio < x->ratio) return -1;
    return 0;
}

ReadingPlanResult plan_reading_greedy(const BookCatalog *cat, int time_budget_minutes) {
    ReadingPlanResult res;
    memset(&res, 0, sizeof(ReadingPlanResult));
    res.time_budget = time_budget_minutes;

    if (!cat || cat->count <= 0 || time_budget_minutes <= 0) {
        return res;
    }

    int n = cat->count;
    if (n > MAX_PLAN_BOOKS) n = MAX_PLAN_BOOKS;

    _GreedyItem items[MAX_PLAN_BOOKS];
    for (int i = 0; i < n; i++) {
        items[i].book = cat->books[i];
        items[i].original_index = i;
        int t = cat->books[i].read_time_minutes;
        if (t <= 0) t = 1; /* Guard against division by zero */
        items[i].ratio = (cat->books[i].rating * 100.0) / (double)t;
    }

    qsort(items, (size_t)n, sizeof(_GreedyItem), _cmp_greedy);

    int remaining_budget = time_budget_minutes;
    for (int i = 0; i < n; i++) {
        if (items[i].book.read_time_minutes <= remaining_budget) {
            if (res.selected_count < MAX_PLAN_BOOKS) {
                res.selected_books[res.selected_count++] = items[i].book;
                res.total_time_minutes += items[i].book.read_time_minutes;
                res.total_rating_score += items[i].book.rating;
                remaining_budget -= items[i].book.read_time_minutes;
            }
        } else {
            if (res.deferred_count < MAX_PLAN_BOOKS) {
                res.deferred_books[res.deferred_count++] = items[i].book;
            }
        }
    }

    return res;
}

/* ==========================================================================
 * METADATA SIMILARITY RECOMMENDER
 *
 * Distance Metric:
 *   dist = (genre_match ? 0 : 50) + |year1 - year2| * 1.5 + |rating1 - rating2| * 10
 * Lower distance indicates higher relevance/similarity.
 * ========================================================================== */

static int _cmp_recom(const void *a, const void *b) {
    const RecommendationItem *x = (const RecommendationItem *)a;
    const RecommendationItem *y = (const RecommendationItem *)b;
    if (x->similarity_distance > y->similarity_distance) return 1;
    if (x->similarity_distance < y->similarity_distance) return -1;
    return 0;
}

RecommendationResult recommend_similar_books(const BookCatalog *cat, int source_index, int top_k) {
    RecommendationResult res;
    res.count = 0;

    if (!cat || source_index < 0 || source_index >= cat->count || top_k <= 0) {
        return res;
    }

    const Book *src = &cat->books[source_index];
    int n = cat->count;
    RecommendationItem *candidates = malloc(sizeof(RecommendationItem) * (size_t)n);
    if (!candidates) return res;

    int cand_count = 0;
    for (int i = 0; i < n; i++) {
        if (i == source_index) continue;
        const Book *other = &cat->books[i];

        double dist = 0.0;
        int same_genre = (str_compare_ci(src->genre, other->genre) == 0);
        dist += (same_genre ? 0.0 : 40.0);
        dist += fabs((double)(src->year - other->year)) * 1.5;
        dist += fabs(src->rating - other->rating) * 10.0;

        candidates[cand_count].book_id = other->id;
        strncpy(candidates[cand_count].title, other->title, TITLE_MAX_LEN - 1);
        strncpy(candidates[cand_count].genre, other->genre, GENRE_MAX_LEN - 1);
        candidates[cand_count].year = other->year;
        candidates[cand_count].rating = other->rating;
        candidates[cand_count].similarity_distance = dist;
        cand_count++;
    }

    qsort(candidates, (size_t)cand_count, sizeof(RecommendationItem), _cmp_recom);

    int pick = (top_k < 10) ? top_k : 10;
    if (pick > cand_count) pick = cand_count;

    for (int i = 0; i < pick; i++) {
        res.items[i] = candidates[i];
    }
    res.count = pick;

    free(candidates);
    return res;
}
