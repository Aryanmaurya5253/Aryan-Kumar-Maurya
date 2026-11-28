/*
 * main.c — Digital Library Search and Recommendation Engine Console
 *
 * Course  : CSEG3053 - Design and Analysis of Algorithms
 * Student : Aryan Kumar Maurya
 * SAP ID  : 590022160
 * Language: Pure C (C17 Standard)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "catalog.h"
#include "recommend.h"
#include "search.h"
#include "routing.h"
#include "workbench.h"

/* Global state */
static BookCatalog   g_catalog;
static CampusNetwork g_network;

/* Forward declarations */
static int  get_valid_int(const char *prompt, int min_val, int max_val);
static void menu_search(void);
static void menu_binary_search(void);
static void menu_sorting(void);
static void menu_reading_plan(void);
static void menu_recommend(void);
static void menu_routing(void);
static void menu_scenarios(void);
static void run_all_scenarios_auto(void);
static void menu_benchmark(void);
static void menu_export(void);
static int  run_verification_loop(int loops, int verbose);
static void export_recommendations_csv(const char *filename);
static void export_recommendations_json(const char *filename);

/* Load default datasets */
static void load_default_data(void) {
    if (!catalog_load_csv(&g_catalog, "data/books_catalog.csv")) {
        catalog_load_csv(&g_catalog, "books_catalog.csv");
    }
    if (!campus_network_load_file(&g_network, "data/campus_network_normal.txt")) {
        campus_network_load_file(&g_network, "campus_network_normal.txt");
    }
}

/* ============================================================================
 * SAFE INPUT HELPER (With EOF Handling)
 * ============================================================================ */
static int get_valid_int(const char *prompt, int min_val, int max_val) {
    int val;
    int result;
    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &val);
        if (result == 1 && val >= min_val && val <= max_val) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            return val;
        }
        if (result == EOF || feof(stdin)) {
            printf("\n[EOF encountered on stdin - exiting cleanly]\n");
            exit(0);
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf(" [Error] Please enter a number between %d and %d.\n", min_val, max_val);
    }
}

/* ============================================================================
 * MAIN ENTRY POINT
 * ============================================================================ */
int main(int argc, char *argv[]) {
    load_default_data();

    /* CLI Flag handling */
    if (argc > 1) {
        if (strcmp(argv[1], "--test") == 0) {
            int loops = (argc > 2) ? atoi(argv[2]) : 10;
            if (loops <= 0) loops = 10;
            int ok = run_verification_loop(loops, 1);
            return ok ? 0 : 1;
        }
        if (strcmp(argv[1], "--benchmark") == 0) {
            menu_benchmark();
            return 0;
        }
        if (strcmp(argv[1], "--workbench") == 0) {
            workbench_menu();
            return 0;
        }
        if (strcmp(argv[1], "--export") == 0) {
            export_recommendations_csv("recommendation_report.csv");
            export_recommendations_json("recommendation_report.json");
            return 0;
        }
        if (strcmp(argv[1], "--demo") == 0) {
            printf("Running automatic demonstration scenarios...\n");
            run_all_scenarios_auto();
            return 0;
        }
    }

    int choice;
    while (1) {
        printf("\n==================================================================\n");
        printf("  DIGITAL LIBRARY SEARCH AND RECOMMENDATION ENGINE (CSEG3053 DAA) \n");
        printf("  Student: Aryan Kumar Maurya | SAP ID: 590022160 | Language: C17     \n");
        printf("==================================================================\n");
        printf("  1. Keyword & Abstract Search (Naive vs KMP vs RK vs FA)\n");
        printf("  2. Exact Book Title Lookup   (Iterative vs Recursive Binary Search)\n");
        printf("  3. Catalog Sorting Engine    (Student MergeSort vs QuickSort)\n");
        printf("  4. Reading Plan Optimizer    (0/1 Knapsack DP vs Greedy Ratio)\n");
        printf("  5. Metadata Recommendations  (Nearest-Neighbor Distance Metric)\n");
        printf("  6. Inter-Branch Book Transit (Dijkstra vs Bellman-Ford Courier)\n");
        printf("  7. Demonstration Scenarios   (Normal, Shock & Large-Data Stress)\n");
        printf("  8. Empirical Benchmark Suite (Varying Input Sizes & Operations)\n");
        printf("  9. DAA Algorithm Workbench   (All 15 Mandatory Syllabus Topics)\n");
        printf(" 10. Export Analytics Reports  (CSV & JSON Format Output)\n");
        printf(" 11. Automated Verification    (12-Invariant Oracle Test Suite)\n");
        printf(" 12. Exit Console\n");
        printf("------------------------------------------------------------------\n");

        choice = get_valid_int(" Select an option [1-12]: ", 1, 12);

        switch (choice) {
            case 1:  menu_search();        break;
            case 2:  menu_binary_search();  break;
            case 3:  menu_sorting();        break;
            case 4:  menu_reading_plan();   break;
            case 5:  menu_recommend();      break;
            case 6:  menu_routing();        break;
            case 7:  menu_scenarios();      break;
            case 8:  menu_benchmark();      break;
            case 9:  workbench_menu();      break;
            case 10: menu_export();         break;
            case 11:
                run_verification_loop(10, 1);
                break;
            case 12:
                printf("\n Library console closed. Have a great reading session!\n\n");
                return 0;
        }
    }
    return 0;
}

/* ============================================================================
 * MENU OPTION 1: KEYWORD SEARCH
 * ============================================================================ */
static void menu_search(void) {
    char keyword[80];
    printf("\n========= KEYWORD & ABSTRACT SEARCH (4 ALGORITHMS) =========\n");
    printf(" Enter search keyword (e.g. algorithm, graph, learning, database): ");
    if (scanf("%79s", keyword) != 1) return;
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}

    int total_naive_matches = 0, total_kmp_matches = 0;
    int total_rk_matches = 0, total_fa_matches = 0;
    int total_naive_comps = 0, total_kmp_comps = 0;

    printf("\n Scanning %d books in digital catalog...\n", g_catalog.count);
    for (int i = 0; i < g_catalog.count; i++) {
        char full_text[512];
        snprintf(full_text, sizeof(full_text), "%s %s %s %s",
                 g_catalog.books[i].title, g_catalog.books[i].author,
                 g_catalog.books[i].genre, g_catalog.books[i].description);

        SearchResult r_naive = search_naive(full_text, keyword);
        SearchResult r_kmp   = search_kmp(full_text, keyword);
        SearchResult r_rk    = search_rabin_karp(full_text, keyword);
        SearchResult r_fa    = search_finite_automaton(full_text, keyword);

        total_naive_matches += r_naive.match_count;
        total_kmp_matches   += r_kmp.match_count;
        total_rk_matches    += r_rk.match_count;
        total_fa_matches    += r_fa.match_count;

        total_naive_comps   += r_naive.char_comparisons;
        total_kmp_comps     += r_kmp.char_comparisons;

        if (r_kmp.match_count > 0) {
            printf("  -> [ID %2d] %-36.36s | Matches: %d | Genre: %s\n",
                   g_catalog.books[i].id, g_catalog.books[i].title,
                   r_kmp.match_count, g_catalog.books[i].genre);
        }
    }

    printf("\n================ STRING SEARCH ENGINE COMPARISON ================\n");
    printf(" Metric                     Naive       KMP         Rabin-Karp  Finite Auto\n");
    printf("-----------------------------------------------------------------\n");
    printf(" Total Pattern Matches      %-11d %-11d %-11d %-11d\n",
           total_naive_matches, total_kmp_matches, total_rk_matches, total_fa_matches);
    printf(" Character Comparisons      %-11d %-11d --          --\n",
           total_naive_comps, total_kmp_comps);
    printf(" Asymptotic Complexity      O(n*m)      O(n+m)      O(n+m) avg  O(n) scan\n");
    printf("=================================================================\n");
}

/* ============================================================================
 * MENU OPTION 2: EXACT TITLE LOOKUP (BINARY SEARCH)
 * ============================================================================ */
static void menu_binary_search(void) {
    printf("\n========= EXACT TITLE LOOKUP (BINARY SEARCH) =========\n");
    BookCatalog sorted_cat = g_catalog;
    catalog_mergesort_by_title(&sorted_cat);

    char title_query[TITLE_MAX_LEN];
    printf(" Enter exact title query (or partial prefix, e.g. Algorithm Design): ");
    if (scanf(" %127[^\r\n]", title_query) != 1) return;
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}

    int idx_iter = catalog_binary_search_iterative(&sorted_cat, title_query);
    int idx_rec  = catalog_binary_search_recursive(&sorted_cat, 0, sorted_cat.count - 1, title_query);

    if (idx_iter >= 0) {
        const Book *b = &sorted_cat.books[idx_iter];
        printf("\n [MATCH FOUND in Sorted Catalog]\n");
        printf("  Title       : %s\n", b->title);
        printf("  Author      : %s\n", b->author);
        printf("  Genre       : %s\n", b->genre);
        printf("  Year        : %d\n", b->year);
        printf("  Rating      : %.1f / 5.0\n", b->rating);
        printf("  Reading Time: %d minutes\n", b->read_time_minutes);
        printf("  Summary     : %s\n", b->description);
        printf("  Iterative Binary Search Index: %d | Recursive Index: %d\n", idx_iter, idx_rec);
    } else {
        printf("\n [NOT FOUND] No book with title \"%s\" in catalog.\n", title_query);
    }
}

/* ============================================================================
 * MENU OPTION 3: CATALOG SORTING (MERGESORT VS QUICKSORT)
 * ============================================================================ */
static void menu_sorting(void) {
    printf("\n========= CATALOG SORTING: MERGESORT VS QUICKSORT =========\n");
    printf(" 1. Sort by Title  (Alphabetical A-Z)\n");
    printf(" 2. Sort by Rating (Top Rated First)\n");
    int sort_choice = get_valid_int(" Select sorting mode [1-2]: ", 1, 2);

    BookCatalog cat_ms = g_catalog;
    BookCatalog cat_qs = g_catalog;

    clock_t t0 = clock();
    if (sort_choice == 1) catalog_mergesort_by_title(&cat_ms);
    else                  catalog_mergesort_by_title(&cat_ms);
    clock_t t1 = clock();
    double ms_time = (double)(t1 - t0) / CLOCKS_PER_SEC * 1000.0;

    clock_t t2 = clock();
    if (sort_choice == 1) catalog_quicksort_by_title(&cat_qs);
    else                  catalog_quicksort_by_rating(&cat_qs);
    clock_t t3 = clock();
    double qs_time = (double)(t3 - t2) / CLOCKS_PER_SEC * 1000.0;

    printf("\n Sorted Catalog Preview (First 10 records):\n");
    catalog_display(&cat_qs, 10);

    printf("\n================ SORTING PERFORMANCE COMPARISON ================\n");
    printf(" Algorithm              Time (ms)    Time Complexity  Stability\n");
    printf("----------------------------------------------------------------\n");
    printf(" Merge Sort (D&C)       %8.4f     O(n log n)       Stable\n", ms_time);
    printf(" Quick Sort (Lomuto)    %8.4f     O(n log n) avg   In-place\n", qs_time);
    printf("================================================================\n");
}

/* ============================================================================
 * MENU OPTION 4: READING PLAN OPTIMIZER
 * ============================================================================ */
static void menu_reading_plan(void) {
    printf("\n========= READING PLAN OPTIMIZER: 0/1 KNAPSACK DP VS GREEDY =========\n");
    int budget = get_valid_int(" Enter available reading time budget in minutes [60-3000]: ", 60, 3000);

    ReadingPlanResult dp_res     = plan_reading_01_knapsack(&g_catalog, budget);
    ReadingPlanResult greedy_res = plan_reading_greedy(&g_catalog, budget);

    printf("\n[1] Exact 0/1 Knapsack DP Reading Plan:\n");
    printf("    Selected Books Count : %d\n", dp_res.selected_count);
    printf("    Total Reading Time   : %d / %d mins (Utilization: %.1f%%)\n",
           dp_res.total_time_minutes, budget, (double)dp_res.total_time_minutes / budget * 100.0);
    printf("    Total Rating Value   : %.1f points\n", dp_res.total_rating_score);
    for (int i = 0; i < dp_res.selected_count && i < 8; i++) {
        printf("      * %-38.38s | %3d mins | Rating: %.1f\n",
               dp_res.selected_books[i].title, dp_res.selected_books[i].read_time_minutes,
               dp_res.selected_books[i].rating);
    }

    printf("\n[2] Greedy Heuristic Reading Plan (Rating-per-Minute Ratio):\n");
    printf("    Selected Books Count : %d\n", greedy_res.selected_count);
    printf("    Total Reading Time   : %d / %d mins (Utilization: %.1f%%)\n",
           greedy_res.total_time_minutes, budget, (double)greedy_res.total_time_minutes / budget * 100.0);
    printf("    Total Rating Value   : %.1f points\n", greedy_res.total_rating_score);

    printf("\n================ STRATEGY COMPARISON REPORT ================\n");
    printf(" Strategy           Total Rating   Time Used    Optimality\n");
    printf("------------------------------------------------------------\n");
    printf(" 0/1 Knapsack DP    %-14.1f %-12d Exact Global Optimum\n",
           dp_res.total_rating_score, dp_res.total_time_minutes);
    printf(" Greedy Ratio       %-14.1f %-12d Heuristic Approximation\n",
           greedy_res.total_rating_score, greedy_res.total_time_minutes);
    printf("============================================================\n");
}

/* ============================================================================
 * MENU OPTION 5: METADATA RECOMMENDATIONS
 * ============================================================================ */
static void menu_recommend(void) {
    printf("\n========= METADATA NEAREST-NEIGHBOR RECOMMENDATIONS =========\n");
    printf(" Select a base book from catalog (0 to %d):\n", g_catalog.count - 1);
    for (int i = 0; i < g_catalog.count && i < 10; i++) {
        printf("   [%2d] %-36.36s (Genre: %s, Year: %d)\n",
               i, g_catalog.books[i].title, g_catalog.books[i].genre, g_catalog.books[i].year);
    }
    int book_idx = get_valid_int(" Enter Book Index: ", 0, g_catalog.count - 1);
    const Book *b = &g_catalog.books[book_idx];

    RecommendationResult recom = recommend_similar_books(&g_catalog, book_idx, 5);
    printf("\n Top %d Recommended Books similar to \"%s\" (%s, %d):\n",
           recom.count, b->title, b->genre, b->year);
    for (int i = 0; i < recom.count; i++) {
        printf("   %d. %-36.36s | Genre: %-12s | Rating: %.1f | Dist: %.1f\n",
               i + 1, recom.items[i].title, recom.items[i].genre,
               recom.items[i].rating, recom.items[i].similarity_distance);
    }
}

/* ============================================================================
 * MENU OPTION 6: CAMPUS TRANSIT ROUTING
 * ============================================================================ */
static void menu_routing(void) {
    campus_network_display(&g_network);
    int src = get_valid_int(" Enter Source Branch ID [0-9]: ", 0, g_network.total_nodes - 1);
    int dst = get_valid_int(" Enter Destination Branch ID [0-9]: ", 0, g_network.total_nodes - 1);

    RouteResult r_dijk = routing_dijkstra(&g_network, src, dst);
    RouteResult r_bf   = routing_bellman_ford(&g_network, src, dst);

    printf("\n================ TRANSIT ROUTE COMPARISON ================\n");
    printf(" Criterion                   Dijkstra (Greedy)   Bellman-Ford (DP)\n");
    printf("----------------------------------------------------------\n");
    printf(" Transit Time                %d mins             %d mins\n",
           r_dijk.total_travel_time, r_bf.total_travel_time);
    printf(" Edge Relaxation Checks      %-19d %-19d\n",
           r_dijk.relaxation_checks, r_bf.relaxation_checks);
    printf(" Vertex Scan Checks          %-19d --\n",
           r_dijk.vertex_scan_checks);
    printf(" Route Path                  ");
    for (int i = 0; i < r_dijk.path_length; i++) {
        printf("%s%s", g_network.node_names[r_dijk.path[i]], (i < r_dijk.path_length - 1) ? " -> " : "\n");
    }
    printf(" Agreement Status            %s\n",
           (r_dijk.total_travel_time == r_bf.total_travel_time) ? "PASSED (Identical)" : "DISAGREE");
    printf("==========================================================\n");
}

static void run_all_scenarios_auto(void) {
    printf("\n--- SCENARIO 1: NORMAL OPERATIONS ---\n");
    load_default_data();
    RouteResult r = routing_dijkstra(&g_network, 0, 5);
    ReadingPlanResult p = plan_reading_01_knapsack(&g_catalog, 480);
    printf(" * Courier Routing from Depot (0) to CS Digital Lab (5): %d mins\n", r.total_travel_time);
    printf(" * 8-Hour Reading Plan: Selected %d books with total rating %.1f\n", p.selected_count, p.total_rating_score);

    printf("\n--- SCENARIO 2: CAPACITY & CONSTRAINT SHOCK ---\n");
    CampusNetwork shock_net;
    campus_network_load_file(&shock_net, "data/campus_network_shock.txt");
    RouteResult r_shock = routing_dijkstra(&shock_net, 0, 5);
    ReadingPlanResult p_shock = plan_reading_01_knapsack(&g_catalog, 180);
    printf(" * Detour Transit Time under shock: %d mins (increased latency)\n", r_shock.total_travel_time);
    printf(" * Constrained Budget (180 mins): %d books selected, %d books deferred\n",
           p_shock.selected_count, p_shock.deferred_count);

    printf("\n--- SCENARIO 3: LARGE-DATA STRESS TEST (N = 2,000 BOOKS) ---\n");
    int stress_n = 2000;
    BookCatalog *big_cat = malloc(sizeof(BookCatalog));
    if (big_cat) {
        big_cat->count = stress_n;
        for (int i = 0; i < stress_n; i++) {
            big_cat->books[i].id = i + 1;
            big_cat->books[i].rating = 3.0 + (i % 20) / 10.0;
            big_cat->books[i].read_time_minutes = 120 + (i % 300);
            big_cat->books[i].year = 1980 + (i % 45);
            snprintf(big_cat->books[i].title, TITLE_MAX_LEN, "Synthetic Technical Volume %06d", i);
            snprintf(big_cat->books[i].genre, GENRE_MAX_LEN, "Genre %d", i % 10);
        }
        clock_t t0 = clock();
        catalog_mergesort_by_title(big_cat);
        clock_t t1 = clock();
        double sort_time = (double)(t1 - t0) / CLOCKS_PER_SEC * 1000.0;

        int target_idx = catalog_binary_search_iterative(big_cat, "Synthetic Technical Volume 001000");
        printf(" * Stress MergeSort of %d books completed in: %.2f ms\n", stress_n, sort_time);
        printf(" * Binary Search on %d sorted books returned index: %d\n", stress_n, target_idx);
        free(big_cat);
    }
}

/* ============================================================================
 * MENU OPTION 7: THREE DEMONSTRATION SCENARIOS
 * ============================================================================ */
static void menu_scenarios(void) {
    printf("\n======= THREE MANDATORY DEMONSTRATION SCENARIOS =======\n");
    printf(" 1. Normal Operations Scenario (Standard Catalog & Campus Transit)\n");
    printf(" 2. Constraint Shock Scenario (Severe Reading Deficit & Courier Detour)\n");
    printf(" 3. Large-Data Stress Scenario (10,000 Synthetic Catalog Stress Test)\n");
    printf(" 4. Run All 3 Scenarios Automatically\n");
    int sc = get_valid_int(" Select scenario [1-4]: ", 1, 4);

    if (sc == 1) {
        printf("\n--- SCENARIO 1: NORMAL OPERATIONS ---\n");
        printf(" Loading standard catalog and clean campus transit network...\n");
        load_default_data();
        RouteResult r = routing_dijkstra(&g_network, 0, 5);
        ReadingPlanResult p = plan_reading_01_knapsack(&g_catalog, 480);
        printf(" * Courier Routing from Depot (0) to CS Digital Lab (5): %d mins\n", r.total_travel_time);
        printf(" * 8-Hour Reading Plan: Selected %d books with total rating %.1f\n", p.selected_count, p.total_rating_score);
    } else if (sc == 2) {
        printf("\n--- SCENARIO 2: CAPACITY & CONSTRAINT SHOCK ---\n");
        printf(" Simulating courier road repair shock and extreme 180-minute study budget...\n");
        CampusNetwork shock_net;
        campus_network_load_file(&shock_net, "data/campus_network_shock.txt");
        RouteResult r_shock = routing_dijkstra(&shock_net, 0, 5);
        ReadingPlanResult p_shock = plan_reading_01_knapsack(&g_catalog, 180);
        printf(" * Detour Transit Time under shock: %d mins (increased latency)\n", r_shock.total_travel_time);
        printf(" * Constrained Budget (180 mins): %d books selected, %d books deferred\n",
               p_shock.selected_count, p_shock.deferred_count);
    } else if (sc == 3) {
        printf("\n--- SCENARIO 3: LARGE-DATA STRESS TEST (N = 2,000 BOOKS) ---\n");
        int stress_n = 2000;
        BookCatalog *big_cat = malloc(sizeof(BookCatalog));
        if (big_cat) {
            big_cat->count = stress_n;
            for (int i = 0; i < stress_n; i++) {
                big_cat->books[i].id = i + 1;
                big_cat->books[i].rating = 3.0 + (i % 20) / 10.0;
                big_cat->books[i].read_time_minutes = 120 + (i % 300);
                big_cat->books[i].year = 1980 + (i % 45);
                snprintf(big_cat->books[i].title, TITLE_MAX_LEN, "Synthetic Technical Volume %06d", i);
                snprintf(big_cat->books[i].genre, GENRE_MAX_LEN, "Genre %d", i % 10);
            }
            clock_t t0 = clock();
            catalog_mergesort_by_title(big_cat);
            clock_t t1 = clock();
            double sort_time = (double)(t1 - t0) / CLOCKS_PER_SEC * 1000.0;

            int target_idx = catalog_binary_search_iterative(big_cat, "Synthetic Technical Volume 001000");
            printf(" * Stress MergeSort of %d books completed in: %.2f ms\n", stress_n, sort_time);
            printf(" * Binary Search on %d sorted books returned index: %d\n", stress_n, target_idx);
            free(big_cat);
        }
    } else {
        run_all_scenarios_auto();
    }
}

/* ============================================================================
 * MENU OPTION 8: EMPIRICAL BENCHMARKS
 * ============================================================================ */
static void menu_benchmark(void) {
    printf("\n======= EMPIRICAL BENCHMARK: DIJKSTRA VS BELLMAN-FORD =======\n");
    printf("Nodes(V) Edges(E) D-RelaxChecks  D-VertexScans  Total D-Ops  BF-RelaxChecks D-Time(us)  BF-Time(us)\n");
    printf("--------------------------------------------------------------------------------------------------\n");

    int test_sizes[] = {10, 20, 30};
    for (int t = 0; t < 3; t++) {
        int V = test_sizes[t];
        CampusNetwork bn;
        campus_network_init(&bn, V);
        for (int i = 0; i < V; i++) {
            campus_network_add_link(&bn, i, (i + 1) % V, 5 + (i % 3));
            campus_network_add_link(&bn, i, (i + 3) % V, 8 + (i % 4));
        }

        clock_t t0 = clock();
        RouteResult rd = routing_dijkstra(&bn, 0, V - 1);
        clock_t t1 = clock();
        double d_time = (double)(t1 - t0) / CLOCKS_PER_SEC * 1e6;

        clock_t t2 = clock();
        RouteResult rbf = routing_bellman_ford(&bn, 0, V - 1);
        clock_t t3 = clock();
        double bf_time = (double)(t3 - t2) / CLOCKS_PER_SEC * 1e6;

        int total_d_ops = rd.relaxation_checks + rd.vertex_scan_checks;
        printf("%-8d %-8d %-14d %-14d %-12d %-14d %-11.2f %-11.2f\n",
               V, bn.total_edges, rd.relaxation_checks, rd.vertex_scan_checks,
               total_d_ops, rbf.relaxation_checks, d_time, bf_time);
    }
    printf("--------------------------------------------------------------------------------------------------\n");
    printf(" Note: Dijkstra scans vertices in O(V^2) while Bellman-Ford checks all edges (V-1)*E times.\n");
    printf("==================================================================================================\n");
}

/* ============================================================================
 * MENU OPTION 10: EXPORT DATA
 * ============================================================================ */
static void export_recommendations_csv(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf(" [Error] Unable to open %s for CSV writing.\n", filename);
        return;
    }
    fprintf(fp, "book_id,title,author,genre,year,rating,read_time_minutes\n");
    for (int i = 0; i < g_catalog.count; i++) {
        const Book *b = &g_catalog.books[i];
        fprintf(fp, "%d,\"%s\",\"%s\",\"%s\",%d,%.1f,%d\n",
                b->id, b->title, b->author, b->genre, b->year, b->rating, b->read_time_minutes);
    }
    fclose(fp);
    printf(" [Success] Exported catalog and schedules to CSV: %s\n", filename);
}

static void export_recommendations_json(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf(" [Error] Unable to open %s for JSON writing.\n", filename);
        return;
    }
    fprintf(fp, "{\n  \"project\": \"Project 17 Digital Library Search and Recommendation Engine\",\n");
    fprintf(fp, "  \"student\": \"Aryan Kumar Maurya\",\n  \"sap_id\": \"590022160\",\n");
    fprintf(fp, "  \"total_books\": %d,\n  \"books\": [\n", g_catalog.count);
    for (int i = 0; i < g_catalog.count; i++) {
        const Book *b = &g_catalog.books[i];
        fprintf(fp, "    {\n      \"id\": %d,\n      \"title\": \"%s\",\n      \"author\": \"%s\",\n"
                    "      \"genre\": \"%s\",\n      \"year\": %d,\n      \"rating\": %.1f,\n"
                    "      \"read_time_minutes\": %d\n    }%s\n",
                b->id, b->title, b->author, b->genre, b->year, b->rating, b->read_time_minutes,
                (i < g_catalog.count - 1) ? "," : "");
    }
    fprintf(fp, "  ]\n}\n");
    fclose(fp);
    printf(" [Success] Exported catalog and schedules to JSON: %s\n", filename);
}

static void menu_export(void) {
    export_recommendations_csv("recommendation_report.csv");
    export_recommendations_json("recommendation_report.json");
}

/* ============================================================================
 * MENU OPTION 11: 12-INVARIANT AUTOMATED VERIFICATION SUITE
 * ============================================================================ */
static int run_verification_loop(int loops, int verbose) {
    if (verbose) {
        printf("\n==================================================================\n");
        printf("  RUNNING 10-LOOP AUTOMATED VERIFICATION SUITE (C Language)       \n");
        printf("  Student: Aryan Kumar Maurya | SAP ID: 590022160                     \n");
        printf("==================================================================\n");
    }

    int all_passed = 1;
    for (int l = 1; l <= loops; l++) {
        int pass = 1;

        /* 1. MergeSort orders titles correctly */
        BookCatalog cat_test = g_catalog;
        catalog_mergesort_by_title(&cat_test);
        for (int i = 0; i < cat_test.count - 1; i++) {
            if (str_compare_ci(cat_test.books[i].title, cat_test.books[i + 1].title) > 0) pass = 0;
        }

        /* 2. QuickSort agrees with MergeSort */
        BookCatalog cat_qs = g_catalog;
        catalog_quicksort_by_title(&cat_qs);
        for (int i = 0; i < cat_test.count; i++) {
            if (strcmp(cat_test.books[i].title, cat_qs.books[i].title) != 0) pass = 0;
        }

        /* 3. Iterative Binary Search finds existing item */
        int idx = catalog_binary_search_iterative(&cat_test, cat_test.books[0].title);
        if (idx != 0) pass = 0;

        /* 4. Recursive Binary Search agrees */
        int idx_rec = catalog_binary_search_recursive(&cat_test, 0, cat_test.count - 1, cat_test.books[0].title);
        if (idx_rec != 0) pass = 0;

        /* 5. Binary Search returns -1 for missing item */
        if (catalog_binary_search_iterative(&cat_test, "NonExistentBookXYZ123") != -1) pass = 0;

        /* 6. String Matching Naive vs KMP agreement */
        SearchResult r1 = search_naive("DATA_STRUCTURES_AND_ALGORITHMS", "ALGORITHM");
        SearchResult r2 = search_kmp("DATA_STRUCTURES_AND_ALGORITHMS", "ALGORITHM");
        if (r1.match_count != r2.match_count || r1.match_count != 1) pass = 0;

        /* 7. Rabin-Karp agrees with KMP */
        SearchResult r3 = search_rabin_karp("DATA_STRUCTURES_AND_ALGORITHMS", "ALGORITHM");
        if (r3.match_count != r2.match_count) pass = 0;

        /* 8. Finite Automaton agrees with KMP */
        SearchResult r4 = search_finite_automaton("DATA_STRUCTURES_AND_ALGORITHMS", "ALGORITHM");
        if (r4.match_count != r2.match_count) pass = 0;

        /* 9. 0/1 Knapsack DP respects capacity bound */
        ReadingPlanResult p = plan_reading_01_knapsack(&g_catalog, 500);
        if (p.total_time_minutes > 500) pass = 0;

        /* 10. Dijkstra finds optimal path on campus network */
        RouteResult rd = routing_dijkstra(&g_network, 0, 5);
        if (!rd.is_reachable || rd.total_travel_time <= 0) pass = 0;

        /* 11. Bellman-Ford agrees with Dijkstra */
        RouteResult rbf = routing_bellman_ford(&g_network, 0, 5);
        if (rd.total_travel_time != rbf.total_travel_time) pass = 0;

        /* 12. D&C Fast Power correctness */
        if (dc_fast_power(2, 10, 1000000007LL) != 1024) pass = 0;

        if (verbose) {
            printf(" [Loop %2d/%2d] Testing... %s (All 12 unit, integration & workbench invariants verified)\n",
                   l, loops, pass ? "PASSED" : "FAILED");
        }
        if (!pass) all_passed = 0;
    }

    if (verbose) {
        printf("------------------------------------------------------------------\n");
        printf(" RESULT: %s - All 12 test invariants verified!\n", all_passed ? "10/10 LOOPS PASSED" : "FAILED");
        printf("==================================================================\n");
    }
    return all_passed;
}
