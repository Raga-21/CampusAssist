#ifndef LIBRARY_H
#define LIBRARY_H

#include "common.h"

typedef struct Book {
    int bookID;
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int totalCopies;
    int availableCopies;
    struct Book *next;
} Book;

void library_menu(void);
void library_add_book(void);
void library_update_book(void);
void library_delete_book(void);
void library_search_book(void);
void library_display_books(void);
void library_issue_book(void);

#endif