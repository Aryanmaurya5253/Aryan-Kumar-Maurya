/*
 * recommend.h — Reading Plan Optimizer & Book Recommendation Engine
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#ifndef RECOMMEND_H
#define RECOMMEND_H

#include "catalog.h"

#define MAX_PLAN_BOOKS 128

typedef struct {
    Book selected_books[MAX_PLAN_BOOKS];
    int selected_count;
    Book deferred_books[MAX_PLAN_BOOKS];
    int deferred_count;
    double total_rating_score;
    int total_time_minutes;
    int time_budget;
} ReadingPlanResult;

typedef struct {
    int book_id;
    char title[TITLE_MAX_LEN];
    char genre[GENRE_MAX_LEN];
    int year;
    double rating;
    double similarity_distance; /* Lower is more similar */
} RecommendationItem;

typedef struct {
    RecommendationItem items[10];
    int count;
} RecommendationResult;

/* 0/1 Knapsack DP Reading Plan Optimizer (Exact Optimum) */
ReadingPlanResult plan_reading_01_knapsack(const BookCatalog *cat, int time_budget_minutes);

/* Greedy Reading Plan (Heuristic by rating/time ratio) */
ReadingPlanResult plan_reading_greedy(const BookCatalog *cat, int time_budget_minutes);

/* Metadata Nearest-Neighbor Recommender */
RecommendationResult recommend_similar_books(const BookCatalog *cat, int source_index, int top_k);

#endif /* RECOMMEND_H */
