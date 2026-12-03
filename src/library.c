#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"
#include "utils.h"
#include "library.h"

static Book *head = NULL;

Book *library_find_book_by_id(int book_id) {
    Book *current = head;
    while (current != NULL) {
        if (current->bookID == book_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* Case-insensitive substring match for book titles */
static int title_matches(const char *title, const char *query) {
    if (title == NULL || query == NULL || query[0] == '\0') {
        return 0;
    }

    size_t t_len = strlen(title);
    size_t q_len = strlen(query);
    if (q_len > t_len) {
        return 0;
    }

    for (size_t i = 0; i <= t_len - q_len; i++) {
        size_t j = 0;
        while (j < q_len &&
               tolower((unsigned char)title[i + j]) == tolower((unsigned char)query[j])) {
            j++;
        }
        if (j == q_len) {
            return 1;
        }
    }
    return 0;
}

static void copy_trimmed_line(char *dest, size_t dest_size, const char *src) {
    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0';

    size_t len = strlen(dest);
    while (len > 0 && (dest[len - 1] == '\n' || dest[len - 1] == '\r')) {
        dest[--len] = '\0';
    }
}

void library_add_book(void) {
    int id = 0;
    int total = 0;
    char title_buf[MAX_TITLE_LEN];
    char author_buf[MAX_AUTHOR_LEN];

    if (!safe_read_int("Enter Book ID: ", &id) || id <= 0) {
        printf("Invalid Book ID. Enter a positive integer.\n");
        return;
    }

    if (library_find_book_by_id(id) != NULL) {
        printf("Error: Book with ID %d already exists.\n", id);
        return;
    }

    if (!safe_read_string("Enter Book Title: ", title_buf, sizeof(title_buf))) {
        printf("Failed to read title.\n");
        return;
    }
    copy_trimmed_line(title_buf, sizeof(title_buf), title_buf);
    if (title_buf[0] == '\0') {
        printf("Error: Title cannot be empty.\n");
        return;
    }

    if (!safe_read_string("Enter Author Name: ", author_buf, sizeof(author_buf))) {
        printf("Failed to read author.\n");
        return;
    }
    copy_trimmed_line(author_buf, sizeof(author_buf), author_buf);
    if (author_buf[0] == '\0') {
        printf("Error: Author cannot be empty.\n");
        return;
    }

    if (!safe_read_int("Enter Total Copies: ", &total) || total <= 0) {
        printf("Error: Total copies must be greater than 0.\n");
        return;
    }

    Book *new_node = (Book *)malloc(sizeof(Book));
    if (new_node == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    new_node->bookID = id;
    strcpy(new_node->title, title_buf);
    strcpy(new_node->author, author_buf);
    new_node->totalCopies = total;
    new_node->availableCopies = total;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        Book *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }

    printf("Book added successfully (ID: %d).\n", new_node->bookID);
}

void library_display_books(void) {
    if (head == NULL) {
        printf("No books available in the library.\n");
        return;
    }

    printf("\n%-8s %-30s %-25s %-10s %-10s\n",
           "ID", "Title", "Author", "Total", "Available");
    printf("---------------------------------------------------------------------------------------\n");

    Book *current = head;
    while (current != NULL) {
        printf("%-8d %-30s %-25s %-10d %-10d\n",
               current->bookID,
               current->title,
               current->author,
               current->totalCopies,
               current->availableCopies);
        current = current->next;
    }
}

void library_search_book(void) {
    int mode = 0;
    printf("Search by:\n");
    printf("1. Book ID\n");
    printf("2. Book Title\n");

    if (!safe_read_int("Enter option: ", &mode)) {
        printf("Invalid option.\n");
        return;
    }

    int matches = 0;
    if (mode == 1) {
        int id = 0;
        if (!safe_read_int("Enter Book ID: ", &id)) {
            printf("Invalid Book ID.\n");
            return;
        }

        Book *book = library_find_book_by_id(id);
        if (book != NULL) {
            printf("Found -> ID: %d | Title: %s | Author: %s | Total: %d | Available: %d\n",
                   book->bookID, book->title, book->author,
                   book->totalCopies, book->availableCopies);
            matches = 1;
        }
    } else if (mode == 2) {
        char query[MAX_TITLE_LEN];
        if (!safe_read_string("Enter Title to search: ", query, sizeof(query))) {
            printf("Invalid search input.\n");
            return;
        }
        copy_trimmed_line(query, sizeof(query), query);
        if (query[0] == '\0') {
            printf("Search title cannot be empty.\n");
            return;
        }

        Book *current = head;
        while (current != NULL) {
            if (title_matches(current->title, query)) {
                printf("Found -> ID: %d | Title: %s | Author: %s | Total: %d | Available: %d\n",
                       current->bookID, current->title, current->author,
                       current->totalCopies, current->availableCopies);
                matches++;
            }
            current = current->next;
        }
    } else {
        printf("Invalid search choice.\n");
        return;
    }

    if (matches == 0) {
        printf("No matching book found.\n");
    }
}

void library_update_book(void) {
    int id = 0;
    if (!safe_read_int("Enter Book ID to update: ", &id)) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *book = library_find_book_by_id(id);
    if (book == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    char new_title[MAX_TITLE_LEN];
    char new_author[MAX_AUTHOR_LEN];
    int new_total = 0;

    if (!safe_read_string("Enter New Title: ", new_title, sizeof(new_title))) {
        printf("Failed to read title.\n");
        return;
    }
    copy_trimmed_line(new_title, sizeof(new_title), new_title);
    if (new_title[0] == '\0') {
        printf("Error: Title cannot be empty.\n");
        return;
    }

    if (!safe_read_string("Enter New Author: ", new_author, sizeof(new_author))) {
        printf("Failed to read author.\n");
        return;
    }
    copy_trimmed_line(new_author, sizeof(new_author), new_author);
    if (new_author[0] == '\0') {
        printf("Error: Author cannot be empty.\n");
        return;
    }

    if (!safe_read_int("Enter New Total Copies: ", &new_total) || new_total <= 0) {
        printf("Error: Total copies must be greater than 0.\n");
        return;
    }

    int issued_count = book->totalCopies - book->availableCopies;
    if (new_total < issued_count) {
        printf("Error: Cannot set total copies (%d) below issued copies (%d).\n",
               new_total, issued_count);
        return;
    }

    strcpy(book->title, new_title);
    strcpy(book->author, new_author);
    book->totalCopies = new_total;
    book->availableCopies = new_total - issued_count;

    printf("Book updated successfully.\n");
}

void library_delete_book(void) {
    int id = 0;
    if (!safe_read_int("Enter Book ID to delete: ", &id)) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *current = head;
    Book *prev = NULL;

    while (current != NULL && current->bookID != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    if (current->availableCopies < current->totalCopies) {
        printf("Error: Cannot delete book while copies are issued (%d issued).\n",
               current->totalCopies - current->availableCopies);
        return;
    }

    /* Once reservation module exposes a check function, also block deletion
       if active reservations exist for current->bookID. */

    if (prev == NULL) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    printf("Book with ID %d deleted successfully.\n", id);
}

void library_issue_book(void) {
    int id = 0;
    if (!safe_read_int("Enter Book ID to issue: ", &id)) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *book = library_find_book_by_id(id);
    if (book == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    if (book->availableCopies <= 0) {
        printf("No copies of \"%s\" are currently available to issue.\n", book->title);
        return;
    }

    book->availableCopies--;
    printf("Book issued successfully. Remaining available copies: %d\n", book->availableCopies);
}

void library_return_book(void) {
    int id = 0;
    if (!safe_read_int("Enter Book ID to return: ", &id)) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *book = library_find_book_by_id(id);
    if (book == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    if (book->availableCopies >= book->totalCopies) {
        printf("Error: All copies of \"%s\" are already in the library.\n", book->title);
        return;
    }

    book->availableCopies++;
    printf("Book returned successfully. Available copies: %d\n", book->availableCopies);
}

void library_free_all(void) {
    Book *current = head;
    while (current != NULL) {
        Book *next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

void library_menu(void) {
    int choice = 0;
    do {
        print_banner("Library Management System");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Issue Book\n");
        printf("7. Return Book\n");
        printf("8. Back to Main Menu\n");

        if (!safe_read_int("Enter your choice: ", &choice)) {
            printf("Invalid input. Please enter a number from 1 to 8.\n");
            pause_console();
            continue;
        }

        switch (choice) {
            case 1:
                library_add_book();
                break;
            case 2:
                library_display_books();
                break;
            case 3:
                library_search_book();
                break;
            case 4:
                library_update_book();
                break;
            case 5:
                library_delete_book();
                break;
            case 6:
                library_issue_book();
                break;
            case 7:
                library_return_book();
                break;
            case 8:
                printf("Returning to Main Menu...\n");
                break;
            default:
                printf("Invalid choice. Please enter a number from 1 to 8.\n");
                break;
        }

        if (choice != 8) {
            pause_console();
        }
    } while (choice != 8);
}