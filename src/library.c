#include "library.h"
#include "utils.h"
#include "reservation.h"
#include "student.h"

#include <errno.h>
#include <math.h>

/* Book linked list */
static Book *head = NULL;

/* Active borrowing records */
static BorrowRecord *borrowHead = NULL;

/* Transaction ID counter */
static int nextTransactionID = 1;

/* Prevent loading the same data repeatedly */
static bool libraryDataLoaded = false;

/* --------------------------------------------------
   BOOK SEARCH
-------------------------------------------------- */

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

/* --------------------------------------------------
   BORROWING HELPER FUNCTIONS
-------------------------------------------------- */

/* Count books borrowed by a student */
static int count_student_borrowings(int studentID)
{
    int count = 0;
    BorrowRecord *current = borrowHead;

    while (current != NULL)
    {
        if (current->studentID == studentID)
            count++;

        current = current->next;
    }

    return count;
}

/* Check whether a student already borrowed this book */
static bool student_has_book(int studentID, int bookID)
{
    BorrowRecord *current = borrowHead;

    while (current != NULL)
    {
        if (current->studentID == studentID &&
            current->bookID == bookID)
        {
            return true;
        }

        current = current->next;
    }

    return false;
}

/* Count active loans for a particular book */
static int count_book_borrowings(int bookID)
{
    int count = 0;
    BorrowRecord *current = borrowHead;

    while (current != NULL)
    {
        if (current->bookID == bookID)
            count++;

        current = current->next;
    }

    return count;
}

/* --------------------------------------------------
   SAVE BOOK DATA
-------------------------------------------------- */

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

/* --------------------------------------------------
   SAVE BORROWING DATA
-------------------------------------------------- */

static void borrow_save_data(void)
{
    FILE *file = fopen("data/borrowings.txt", "w");

    if (file == NULL)
    {
        printf("Error saving borrowing records!\n");
        return;
    }

    BorrowRecord *current = borrowHead;

    while (current != NULL)
    {
        fprintf(file, "%d|%d|%d\n",
                current->transactionID,
                current->studentID,
                current->bookID);

        current = current->next;
    }

    fclose(file);
}

/* --------------------------------------------------
   LOAD BORROWING DATA
-------------------------------------------------- */

static void borrow_load_data(void)
{
    FILE *file = fopen("data/borrowings.txt", "r");

    if (file == NULL)
        return;

    char line[128];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        int transactionID;
        int studentID;
        int bookID;
        int consumed = 0;

        if (sscanf(line, "%d|%d|%d%n",
                   &transactionID,
                   &studentID,
                   &bookID,
                   &consumed) != 3)
        {
            continue;
        }

        if (line[consumed] != '\n' &&
            line[consumed] != '\0')
        {
            continue;
        }

        if (transactionID <= 0 ||
            studentID <= 0 ||
            bookID <= 0)
        {
            continue;
        }

        /* Student must exist */
        if (!student_exists(studentID))
            continue;

        /* Book must exist */
        Book *book = library_find_book_by_id(bookID);

        if (book == NULL)
            continue;

        /* Prevent duplicate transaction IDs */
        bool duplicate = false;

        BorrowRecord *check = borrowHead;

        while (check != NULL)
        {
            if (check->transactionID == transactionID ||
                (check->studentID == studentID &&
                 check->bookID == bookID))
            {
                duplicate = true;
                break;
            }

            check = check->next;
        }

        if (duplicate)
            continue;

        /* Enforce borrowing limit */
        if (count_student_borrowings(studentID) >= MAX_BORROW_LIMIT)
            continue;

        /* Do not load more loans than the book's issued copies */
        int issuedCopies = book->totalCopies - book->availableCopies;

        if (count_book_borrowings(bookID) >= issuedCopies)
            continue;

        BorrowRecord *newRecord = malloc(sizeof(BorrowRecord));

        if (newRecord == NULL)
        {
            printf("Memory allocation failed while loading borrowings!\n");
            break;
        }

        newRecord->transactionID = transactionID;
        newRecord->studentID = studentID;
        newRecord->bookID = bookID;

        newRecord->next = borrowHead;
        borrowHead = newRecord;

        if (transactionID >= nextTransactionID)
            nextTransactionID = transactionID + 1;
    }

    fclose(file);
}

/* --------------------------------------------------
   LOAD BOOK DATA
-------------------------------------------------- */

void library_load_data(void)
{
    if (libraryDataLoaded)
        return;

    FILE *file = fopen("data/books.txt", "r");

    if (file != NULL)
    {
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
            {
                continue;
            }

            if (line[consumed] != '\n' &&
                line[consumed] != '\0')
            {
                continue;
            }

            if (temp.bookID <= 0 ||
                temp.totalCopies <= 0 ||
                temp.availableCopies < 0 ||
                temp.availableCopies > temp.totalCopies ||
                temp.title[0] == '\0' ||
                temp.author[0] == '\0')
            {
                continue;
            }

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

    /* Load borrowing records after loading books */
    borrow_load_data();

    libraryDataLoaded = true;
}

/* --------------------------------------------------
   ADD BOOK
-------------------------------------------------- */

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

/* --------------------------------------------------
   DISPLAY BOOKS
-------------------------------------------------- */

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

/* --------------------------------------------------
   SEARCH BY ID
-------------------------------------------------- */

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

/* --------------------------------------------------
   CASE-INSENSITIVE STRING COMPARISON
-------------------------------------------------- */

static int compare_strings_ignore_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
        {
            return 0;
        }

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* --------------------------------------------------
   SEARCH BY TITLE
-------------------------------------------------- */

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

/* --------------------------------------------------
   UPDATE BOOK
-------------------------------------------------- */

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

/* --------------------------------------------------
   DELETE BOOK
-------------------------------------------------- */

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

    if (current->availableCopies != current->totalCopies ||
        count_book_borrowings(id) > 0)
    {
        printf("Cannot delete! Some copies are issued.\n");
        return;
    }

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    free(current);

    library_save_data();

    printf("\nBook deleted successfully!\n");
}

/* --------------------------------------------------
   ISSUE BOOK TO STUDENT
-------------------------------------------------- */

StatusCode library_issue_to_student(int studentID, int bookID)
{
    if (!student_exists(studentID))
        return ERR_NOT_FOUND;

    Book *book = library_find_book_by_id(bookID);

    if (book == NULL)
        return ERR_NOT_FOUND;

    if (count_student_borrowings(studentID) >= MAX_BORROW_LIMIT)
        return ERR_ACTIVE_DEPENDENCY;

    if (student_has_book(studentID, bookID))
        return ERR_DUPLICATE;

    if (book->availableCopies <= 0)
        return ERR_OUT_OF_STOCK;

    BorrowRecord *newRecord = malloc(sizeof(BorrowRecord));

    if (newRecord == NULL)
        return ERR_MEMORY;

    newRecord->transactionID = nextTransactionID++;
    newRecord->studentID = studentID;
    newRecord->bookID = bookID;

    newRecord->next = borrowHead;
    borrowHead = newRecord;

    book->availableCopies--;

    library_save_data();
    borrow_save_data();

    return STATUS_SUCCESS;
}

/* --------------------------------------------------
   RETURN BOOK FROM STUDENT
-------------------------------------------------- */

StatusCode library_return_from_student(int studentID, int bookID)
{
    Book *book = library_find_book_by_id(bookID);

    if (book == NULL)
        return ERR_NOT_FOUND;

    BorrowRecord *current = borrowHead;
    BorrowRecord *previous = NULL;

    while (current != NULL)
    {
        if (current->studentID == studentID &&
            current->bookID == bookID)
        {
            break;
        }

        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return ERR_INVALID_INPUT;

    if (book->availableCopies >= book->totalCopies)
        return ERR_INVALID_INPUT;

    if (previous == NULL)
        borrowHead = current->next;
    else
        previous->next = current->next;

    free(current);

book->availableCopies++;

library_save_data();
borrow_save_data();

/* Automatically process the next eligible reservation */
reservation_process_for_book(bookID);

return STATUS_SUCCESS;
}

/* --------------------------------------------------
   ISSUE BOOK THROUGH MENU
-------------------------------------------------- */

void library_issue_book(void)
{
    int studentID;
    int bookID;

    if (!safe_read_int("Enter Student ID: ", &studentID) ||
        !safe_read_int("Enter Book ID to issue: ", &bookID))
    {
        printf("Invalid input!\n");
        return;
    }

    StatusCode result =
        library_issue_to_student(studentID, bookID);

    switch (result)
    {
        case STATUS_SUCCESS:
            printf("\nBook issued successfully!\n");
            break;

        case ERR_NOT_FOUND:
            printf("Student or book not found!\n");
            break;

        case ERR_OUT_OF_STOCK:
            printf("No copies available!\n");
            break;

        case ERR_ACTIVE_DEPENDENCY:
            printf("Student has reached the borrowing limit of %d books!\n",
                   MAX_BORROW_LIMIT);
            break;

        case ERR_DUPLICATE:
            printf("This student has already borrowed this book!\n");
            break;

        case ERR_MEMORY:
            printf("Memory allocation failed!\n");
            break;

        default:
            printf("Unable to issue book!\n");
    }
}

/* --------------------------------------------------
   RETURN BOOK THROUGH MENU
-------------------------------------------------- */

void library_return_book(void)
{
    int studentID;
    int bookID;

    if (!safe_read_int("Enter Student ID: ", &studentID) ||
        !safe_read_int("Enter Book ID to return: ", &bookID))
    {
        printf("Invalid input!\n");
        return;
    }

    StatusCode result =
        library_return_from_student(studentID, bookID);

    if (result == STATUS_SUCCESS)
    {
        printf("\nBook returned successfully!\n");
    }
    else if (result == ERR_NOT_FOUND)
    {
        printf("Book not found!\n");
    }
    else
    {
        printf("No active borrowing record found for this student and book!\n");
    }
}

/* --------------------------------------------------
   FREE MEMORY
-------------------------------------------------- */

void library_free_all(void)
{
    Book *currentBook = head;

    while (currentBook != NULL)
    {
        Book *temp = currentBook;
        currentBook = currentBook->next;
        free(temp);
    }

    head = NULL;

    BorrowRecord *currentBorrow = borrowHead;

    while (currentBorrow != NULL)
    {
        BorrowRecord *temp = currentBorrow;
        currentBorrow = currentBorrow->next;
        free(temp);
    }

    borrowHead = NULL;

    libraryDataLoaded = false;
}

/* --------------------------------------------------
   LIBRARY MENU
-------------------------------------------------- */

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