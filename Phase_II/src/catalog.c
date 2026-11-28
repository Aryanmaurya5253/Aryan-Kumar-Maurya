/*
 * catalog.c — Library Book Data Structures, CSV Loader, Sorting & Searching
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#include "catalog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Portable replacement for my_strsep() for Windows/MinGW */
static char *my_strsep(char **stringp, const char *delim){
    char *start;
    char *p;

    if (stringp == NULL || *stringp == NULL)
        return NULL;

    start = *stringp;

    for (p = start; *p != '\0'; p++)
    {
        const char *d;

        for (d = delim; *d != '\0'; d++)
        {
            if (*p == *d)
            {
                *p = '\0';
                *stringp = p + 1;
                return start;
            }
        }
    }

    *stringp = NULL;
    return start;
}

int str_compare_ci(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

static void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r' || s[len - 1] == '\n')) {
        s[--len] = '\0';
    }
    size_t start = 0;
    while (s[start] == ' ' || s[start] == '\t') start++;
    if (start > 0) {
        memmove(s, s + start, len - start + 1);
    }
}

int catalog_load_csv(BookCatalog *cat, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    char line[1024];
    cat->count = 0;

    /* Read and skip header line */
    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) && cat->count < MAX_CATALOG_BOOKS) {
        char *token;
        char *rest = line;
        Book b;
        memset(&b, 0, sizeof(Book));

        /* 1. id */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        b.id = atoi(token);

        /* 2. title */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        trim(token);
        strncpy(b.title, token, TITLE_MAX_LEN - 1);

        /* 3. rating */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        b.rating = atof(token);

        /* 4. minutes */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        b.read_time_minutes = atoi(token);

        /* 5. author */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        trim(token);
        strncpy(b.author, token, AUTHOR_MAX_LEN - 1);

        /* 6. genre */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        trim(token);
        strncpy(b.genre, token, GENRE_MAX_LEN - 1);

        /* 7. year */
        token = my_strsep(&rest, ",");
        if (!token) continue;
        b.year = atoi(token);

        /* 8. description (remaining string) */
        if (rest) {
            trim(rest);
            strncpy(b.description, rest, DESC_MAX_LEN - 1);
        }

        if (b.id > 0 && b.title[0] != '\0') {
            cat->books[cat->count++] = b;
        }
    }

    fclose(fp);
    return cat->count;
}

void catalog_display(const BookCatalog *cat, int limit) {
    int n = cat->count;
    if (limit > 0 && limit < n) n = limit;

    printf("\n====================================================================================================\n");
    printf(" ID  | %-38s | %-16s | %-16s | Year | Rating | Read Time \n", "Title", "Author", "Genre");
    printf("----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        const Book *b = &cat->books[i];
        printf(" %-3d | %-38.38s | %-16.16s | %-16.16s | %4d |  %.1f   | %4d mins\n",
               b->id, b->title, b->author, b->genre, b->year, b->rating, b->read_time_minutes);
    }
    printf("====================================================================================================\n");
    if (limit > 0 && cat->count > limit) {
        printf(" [Showing %d of %d books in catalog]\n", limit, cat->count);
    }
}

/* ==========================================================================
 * MERGE SORT (By Title) — O(n log n) Stable Divide & Conquer
 * ========================================================================== */

static void _merge_titles(Book arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Book *L = malloc(sizeof(Book) * (size_t)n1);
    Book *R = malloc(sizeof(Book) * (size_t)n2);
    if (!L || !R) { free(L); free(R); return; }

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (str_compare_ci(L[i].title, R[j].title) <= 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

static void _mergesort_rec(Book arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        _mergesort_rec(arr, l, m);
        _mergesort_rec(arr, m + 1, r);
        _merge_titles(arr, l, m, r);
    }
}

void catalog_mergesort_by_title(BookCatalog *cat) {
    if (cat->count > 1) {
        _mergesort_rec(cat->books, 0, cat->count - 1);
    }
}

/* ==========================================================================
 * QUICK SORT (By Title) — Lomuto Partitioning
 * ========================================================================== */

static int _partition_titles(Book arr[], int low, int high) {
    Book pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (str_compare_ci(arr[j].title, pivot.title) <= 0) {
            i++;
            Book temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    Book temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

static void _quicksort_rec(Book arr[], int low, int high) {
    if (low < high) {
        int pi = _partition_titles(arr, low, high);
        _quicksort_rec(arr, low, pi - 1);
        _quicksort_rec(arr, pi + 1, high);
    }
}

void catalog_quicksort_by_title(BookCatalog *cat) {
    if (cat->count > 1) {
        _quicksort_rec(cat->books, 0, cat->count - 1);
    }
}

/* ==========================================================================
 * QUICK SORT (By Rating Descending)
 * ========================================================================== */

static int _partition_ratings(Book arr[], int low, int high) {
    double pivot_rating = arr[high].rating;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].rating >= pivot_rating) { /* Descending order */
            i++;
            Book temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    Book temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

static void _quicksort_ratings_rec(Book arr[], int low, int high) {
    if (low < high) {
        int pi = _partition_ratings(arr, low, high);
        _quicksort_ratings_rec(arr, low, pi - 1);
        _quicksort_ratings_rec(arr, pi + 1, high);
    }
}

void catalog_quicksort_by_rating(BookCatalog *cat) {
    if (cat->count > 1) {
        _quicksort_ratings_rec(cat->books, 0, cat->count - 1);
    }
}

/* ==========================================================================
 * BINARY SEARCH (Iterative & Recursive)
 * ========================================================================== */

int catalog_binary_search_iterative(const BookCatalog *cat, const char *title) {
    int low = 0, high = cat->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = str_compare_ci(title, cat->books[mid].title);
        if (cmp == 0) return mid;
        if (cmp > 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int catalog_binary_search_recursive(const BookCatalog *cat, int low, int high, const char *title) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    int cmp = str_compare_ci(title, cat->books[mid].title);
    if (cmp == 0) return mid;
    if (cmp > 0) return catalog_binary_search_recursive(cat, mid + 1, high, title);
    return catalog_binary_search_recursive(cat, low, mid - 1, title);
}
