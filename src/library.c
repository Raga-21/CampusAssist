#include "library.h"
#include "utils.h"

static Book *head = NULL;

/* Find a book using its ID */
static Book *find_book(int id)
{
    Book *current = head;

    while (current != NULL)
    {
        if (current->bookID == id)
            return current;

        current = current->next;
    }

    return NULL;
}

/* Add a new book */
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
        printf("Invalid book ID!\n");
        free(newBook);
        return;
    }

    if (find_book(newBook->bookID) != NULL)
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

    printf("\nBook added successfully!\n");
}

/* Display all books */
void library_display_books(void)
{
    Book *current = head;

    if (current == NULL)
    {
        printf("\nNo books available in the library.\n");
        return;
    }

    print_banner("LIBRARY BOOK CATALOGUE");

    while (current != NULL)
    {
        printf("\nBook ID: %d", current->bookID);
        printf("\nTitle: %s", current->title);
        printf("\nAuthor: %s", current->author);
        printf("\nTotal Copies: %d", current->totalCopies);
        printf("\nAvailable Copies: %d\n", current->availableCopies);

        current = current->next;
    }
}

/* Search for a book */
void library_search_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *book = find_book(id);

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

/* Update book details */
void library_update_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID to update: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *book = find_book(id);

    if (book == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    char newTitle[MAX_TITLE_LEN];
    char newAuthor[MAX_AUTHOR_LEN];
    int newTotal;

    if (!safe_read_string("Enter New Title: ",
                          newTitle, MAX_TITLE_LEN) ||
        !safe_read_string("Enter New Author: ",
                          newAuthor, MAX_AUTHOR_LEN) ||
        !safe_read_int("Enter New Total Copies: ", &newTotal))
    {
        printf("Invalid details!\n");
        return;
    }

    if (newTotal < book->totalCopies - book->availableCopies)
    {
        printf("Cannot reduce copies below the number currently issued!\n");
        return;
    }

    if (newTotal <= 0)
    {
        printf("Total copies must be positive!\n");
        return;
    }

    strcpy(book->title, newTitle);
    strcpy(book->author, newAuthor);

    book->availableCopies += newTotal - book->totalCopies;
    book->totalCopies = newTotal;

    printf("\nBook updated successfully!\n");
}

/* Delete a book */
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
        printf("Cannot delete! Some copies are currently issued.\n");
        return;
    }

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    free(current);

    printf("\nBook deleted successfully!\n");
}

/* Issue a book */
void library_issue_book(void)
{
    int id;

    if (!safe_read_int("Enter Book ID to issue: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Book *book = find_book(id);

    if (book == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    if (book->availableCopies <= 0)
    {
        printf("No copies currently available!\n");
        return;
    }

    book->availableCopies--;

    printf("\nBook issued successfully!\n");
    printf("Remaining copies: %d\n", book->availableCopies);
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
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Issue Book\n");
        printf("0. Back to Main Menu\n");

        if (!safe_read_int("\nEnter choice: ", &choice))
        {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice)
        {
            case 1: library_add_book(); break;
            case 2: library_display_books(); break;
            case 3: library_search_book(); break;
            case 4: library_update_book(); break;
            case 5: library_delete_book(); break;
            case 6: library_issue_book(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pause_console();

    } while (choice != 0);
}