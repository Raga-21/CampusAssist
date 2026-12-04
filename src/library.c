#include "library.h"
#include "utils.h"

#include <errno.h>
#include <math.h>

/* Head of the linked list */
static Book *head = NULL;

/* Find book using ID */
Book *library_find_book_by_id(int bookID)
{
    Book *current = head;

    while (current != NULL)
    {
        if (current->bookID == bookID)
            return current;

        current = current->next;
    }

    return NULL;
}

/* Case-insensitive string comparison */
static int compare_strings_ignore_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* Save all books */
void library_save_data(void)
{
    FILE *file = fopen("data/books.txt", "w");

    if (file == NULL)
    {
        printf("Error saving library data!\n");
        return;
    }

    Book *current = head;

    while (current != NULL)
    {
        fprintf(file, "%d|%s|%s|%d|%d\n",
                current->bookID,
                current->title,
                current->author,
                current->totalCopies,
                current->availableCopies);

        current = current->next;
    }

    fclose(file);
}

/* Load books from file */
void library_load_data(void)
{
    FILE *file = fopen("data/books.txt", "r");

    if (file == NULL)
        return;

    char line[256];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        Book temp;
        int consumed = 0;

        if (sscanf(line, "%d|%63[^|]|%63[^|]|%d|%d%n",
                   &temp.bookID,
                   temp.title,
                   temp.author,
                   &temp.totalCopies,
                   &temp.availableCopies,
                   &consumed) != 5)
            continue;

        if (line[consumed] != '\n' && line[consumed] != '\0')
            continue;

        if (temp.bookID <= 0 ||
            temp.totalCopies <= 0 ||
            temp.availableCopies < 0 ||
            temp.availableCopies > temp.totalCopies ||
            temp.title[0] == '\0' ||
            temp.author[0] == '\0')
            continue;

        if (library_find_book_by_id(temp.bookID) != NULL)
            continue;

        Book *newBook = malloc(sizeof(Book));

        if (newBook == NULL)
        {
            printf("Memory allocation failed while loading books!\n");
            break;
        }

        *newBook = temp;
        newBook->next = NULL;

        if (head == NULL)
        {
            head = newBook;
        }
        else
        {
            Book *current = head;

            while (current->next != NULL)
                current = current->next;

            current->next = newBook;
        }
    }

    fclose(file);
}

/* Add a book */
void library_add_book(void)
{
    Book *newBook = malloc(sizeof(Book));

    if (newBook == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    if (!safe_read_int("Enter Book ID: ", &newBook->bookID) ||
        newBook->bookID <= 0)
    {
        printf("Invalid Book ID!\n");
        free(newBook);
        return;
    }

    if (library_find_book_by_id(newBook->bookID) != NULL)
    {
        printf("Book ID already exists!\n");
        free(newBook);
        return;
    }

    if (!safe_read_string("Enter Book Title: ",
                          newBook->title, MAX_TITLE_LEN) ||
        !safe_read_string("Enter Author Name: ",
                          newBook->author, MAX_AUTHOR_LEN) ||
        !safe_read_int("Enter Total Copies: ",
                       &newBook->totalCopies) ||
        newBook->totalCopies <= 0)
    {
        printf("Invalid book details!\n");
        free(newBook);
        return;
    }

    newBook->availableCopies = newBook->totalCopies;
    newBook->next = NULL;

    if (head == NULL)
    {
        head = newBook;
    }
    else
    {
        Book *current = head;

        while (current->next != NULL)
            current = current->next;

        current->next = newBook;
    }

    library_save_data();

    printf("\nBook added successfully!\n");
}

/* Display all books */
void library_display_books(void)
{
    Book *current = head;

    if (current == NULL)
    {
        printf("\nNo books available!\n");
        return;
    }

    print_banner("LIBRARY BOOK CATALOGUE");

    printf("\n%-10s %-25s %-20s %-10s %-10s\n",
           "Book ID", "Title", "Author", "Total", "Available");

    printf("--------------------------------------------------------------------------\n");

    while (current != NULL)
    {
        printf("%-10d %-25s %-20s %-10d %-10d\n",
               current->bookID,
               current->title,
               current->author,
               current->totalCopies,
               current->availableCopies);

        current = current->next;
    }
}

/* Search by Book ID */
void library_search_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *book = library_find_book_by_id(id);

    if (book == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    printf("\nBook Found!\n");
    printf("ID: %d\n", book->bookID);
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Total Copies: %d\n", book->totalCopies);
    printf("Available Copies: %d\n", book->availableCopies);
}

/* Search by title */
void library_search_by_title(void)
{
    char title[MAX_TITLE_LEN];
    int found = 0;

    if (!safe_read_string("Enter Book Title: ",
                          title, MAX_TITLE_LEN))
    {
        printf("Invalid title!\n");
        return;
    }

    Book *current = head;

    while (current != NULL)
    {
        if (compare_strings_ignore_case(current->title, title))
        {
            printf("\nBook ID: %d\n", current->bookID);
            printf("Title: %s\n", current->title);
            printf("Author: %s\n", current->author);
            printf("Available Copies: %d\n",
                   current->availableCopies);

            found = 1;
        }

        current = current->next;
    }

    if (!found)
        printf("No book found with that title!\n");
}

/* Update book */
void library_update_book(void)
{
    int id;
    int newTotal;

    if (!safe_read_int("Enter Book ID to update: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *book = library_find_book_by_id(id);

    if (book == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    char newTitle[MAX_TITLE_LEN];
    char newAuthor[MAX_AUTHOR_LEN];

    if (!safe_read_string("Enter New Title: ",
                          newTitle, MAX_TITLE_LEN) ||
        !safe_read_string("Enter New Author: ",
                          newAuthor, MAX_AUTHOR_LEN) ||
        !safe_read_int("Enter New Total Copies: ", &newTotal))
    {
        printf("Invalid details!\n");
        return;
    }

    int issuedCopies = book->totalCopies - book->availableCopies;

    if (newTotal < issuedCopies || newTotal <= 0)
    {
        printf("Invalid total copies!\n");
        return;
    }

    strcpy(book->title, newTitle);
    strcpy(book->author, newAuthor);

    book->totalCopies = newTotal;
    book->availableCopies = newTotal - issuedCopies;

    library_save_data();

    printf("\nBook updated successfully!\n");
}

/* Delete book */
void library_delete_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID to delete: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *current = head;
    Book *previous = NULL;

    while (current != NULL && current->bookID != id)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    if (current->availableCopies != current->totalCopies)
    {
        printf("Cannot delete! Some copies are issued.\n");
        return;
    }

    /*
       Reservation dependency checks must also be
       performed here when reservation integration
       is implemented.
    */

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    free(current);

    library_save_data();

    printf("\nBook deleted successfully!\n");
}

/* Issue one copy */
StatusCode library_issue_copy(int bookID)
{
    Book *book = library_find_book_by_id(bookID);

    if (book == NULL)
        return ERR_NOT_FOUND;

    if (book->availableCopies <= 0)
        return ERR_OUT_OF_STOCK;

    book->availableCopies--;

    library_save_data();

    return STATUS_SUCCESS;
}

/* Return one copy */
StatusCode library_return_copy(int bookID)
{
    Book *book = library_find_book_by_id(bookID);

    if (book == NULL)
        return ERR_NOT_FOUND;

    if (book->availableCopies >= book->totalCopies)
        return ERR_INVALID_INPUT;

    book->availableCopies++;

    library_save_data();

    return STATUS_SUCCESS;
}

/* Issue book through menu */
void library_issue_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID to issue: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    StatusCode result = library_issue_copy(id);

    if (result == STATUS_SUCCESS)
        printf("\nBook issued successfully!\n");
    else if (result == ERR_NOT_FOUND)
        printf("Book not found!\n");
    else
        printf("No copies available!\n");
}

/* Return book through menu */
void library_return_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID to return: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    StatusCode result = library_return_copy(id);

    if (result == STATUS_SUCCESS)
        printf("\nBook returned successfully!\n");
    else if (result == ERR_NOT_FOUND)
        printf("Book not found!\n");
    else
        printf("Invalid return! All copies are already available.\n");
}

/* Free linked-list memory */
void library_free_all(void)
{
    Book *current = head;

    while (current != NULL)
    {
        Book *temp = current;
        current = current->next;
        free(temp);
    }

    head = NULL;
}

/* Library menu */
void library_menu(void)
{
    int choice;

    do
    {
        print_banner("LIBRARY MANAGEMENT");

        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Search Book by Title\n");
        printf("5. Update Book\n");
        printf("6. Delete Book\n");
        printf("7. Issue Book\n");
        printf("8. Return Book\n");
        printf("0. Back to Main Menu\n");

        if (!safe_read_int("\nEnter choice: ", &choice))
        {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice)
        {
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
                library_search_by_title();
                break;

            case 5:
                library_update_book();
                break;

            case 6:
                library_delete_book();
                break;

            case 7:
                library_issue_book();
                break;

            case 8:
                library_return_book();
                break;

            case 0:
                break;

            default:
                printf("Invalid choice!\n");
        }

        if (choice != 0)
            pause_console();

    } while (choice != 0);
}