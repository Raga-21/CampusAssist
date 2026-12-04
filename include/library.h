#ifndef LIBRARY_H
#define LIBRARY_H

#include "common.h"

typedef struct Book
{
    int bookID;
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int totalCopies;
    int availableCopies;
    struct Book *next;
} Book;

/* Library menu */
void library_menu(void);

/* Book operations */
void library_add_book(void);
void library_display_books(void);
void library_search_book(void);
void library_search_by_title(void);
void library_update_book(void);
void library_delete_book(void);
void library_issue_book(void);
void library_return_book(void);

/* File handling */
void library_load_data(void);
void library_save_data(void);

/* Functions accessible to other modules */
Book *library_find_book_by_id(int bookID);
StatusCode library_issue_copy(int bookID);
StatusCode library_return_copy(int bookID);

/* Memory management */
void library_free_all(void);

#endif