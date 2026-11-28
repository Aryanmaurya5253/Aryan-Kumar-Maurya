/*
 * catalog.h — Library Book Data Structures, CSV Loader, Sorting & Searching
 * Student: Aryan Kumar Maurya | SAP ID: 590022160 | CSEG3053 DAA
 */

#ifndef CATALOG_H
#define CATALOG_H

#define MAX_CATALOG_BOOKS 2500
#define TITLE_MAX_LEN     128
#define AUTHOR_MAX_LEN    80
#define GENRE_MAX_LEN     40
#define DESC_MAX_LEN      256

typedef struct {
    int id;
    char title[TITLE_MAX_LEN];
    double rating;
    int read_time_minutes;
    char author[AUTHOR_MAX_LEN];
    char genre[GENRE_MAX_LEN];
    int year;
    char description[DESC_MAX_LEN];
} Book;

typedef struct {
    Book books[MAX_CATALOG_BOOKS];
    int count;
} BookCatalog;

/* Case-insensitive string comparison helper */
int str_compare_ci(const char *s1, const char *s2);

/* CSV catalog loading */
int catalog_load_csv(BookCatalog *cat, const char *filename);

/* Display catalog */
void catalog_display(const BookCatalog *cat, int limit);

/* Sorting algorithms (Student implementations) */
void catalog_mergesort_by_title(BookCatalog *cat);
void catalog_quicksort_by_title(BookCatalog *cat);
void catalog_quicksort_by_rating(BookCatalog *cat);

/* Binary Search algorithms */
int catalog_binary_search_iterative(const BookCatalog *cat, const char *title);
int catalog_binary_search_recursive(const BookCatalog *cat, int low, int high, const char *title);

#endif /* CATALOG_H */
