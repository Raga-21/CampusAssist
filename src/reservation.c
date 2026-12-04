#include "reservation.h"
#include "student.h"
#include "library.h"
#include "utils.h"

static Reservation *front = NULL;
static Reservation *rear = NULL;

static int nextReservationID = 1;
static long nextArrivalSequence = 1;

static bool dataLoaded = false;

/* Save pending reservations */
static void reservation_save_data(void)
{
    FILE *file = fopen("data/reservations.txt", "w");

    if (file == NULL)
    {
        printf("Error saving reservations!\n");
        return;
    }

    Reservation *current = front;

    while (current != NULL)
    {
        fprintf(file, "%d|%d|%d|%ld\n",
                current->reservationID,
                current->studentID,
                current->bookID,
                current->arrivalSequence);

        current = current->next;
    }

    fclose(file);
}

/* Load pending reservations */
static void reservation_load_data(void)
{
    FILE *file = fopen("data/reservations.txt", "r");

    if (file == NULL)
        return;

    char line[128];
    int id, studentID, bookID, consumed;
    long sequence;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        consumed = 0;

        if (sscanf(line, "%d|%d|%d|%ld%n",
                   &id, &studentID, &bookID,
                   &sequence, &consumed) != 4)
            continue;

        char *remaining = line + consumed;

        while (isspace((unsigned char)*remaining))
            remaining++;

        if (*remaining != '\0' ||
            id <= 0 || studentID <= 0 ||
            bookID <= 0 || sequence <= 0)
            continue;

        if (!student_exists(studentID) ||
            library_find_book_by_id(bookID) == NULL)
            continue;

        Reservation *newNode = malloc(sizeof(Reservation));

        if (newNode == NULL)
            break;

        newNode->reservationID = id;
        newNode->studentID = studentID;
        newNode->bookID = bookID;
        newNode->arrivalSequence = sequence;
        newNode->next = NULL;

        if (rear == NULL)
            front = rear = newNode;
        else
        {
            rear->next = newNode;
            rear = newNode;
        }

        if (id >= nextReservationID)
            nextReservationID = id + 1;

        if (sequence >= nextArrivalSequence)
            nextArrivalSequence = sequence + 1;
    }

    fclose(file);
}

/* Add a reservation */
void reservation_add(void)
{
    int studentID, bookID;

    print_banner("ADD BOOK RESERVATION");

    if (!safe_read_int("Enter Student ID: ", &studentID) ||
        studentID <= 0)
    {
        printf("Invalid student ID!\n");
        return;
    }

    if (!student_exists(studentID))
    {
        printf("Student not found!\n");
        return;
    }

    if (!safe_read_int("Enter Book ID: ", &bookID) ||
        bookID <= 0)
    {
        printf("Invalid book ID!\n");
        return;
    }

    Book *book = library_find_book_by_id(bookID);

    if (book == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    if (book->availableCopies > 0)
    {
        printf("Book is currently available.\n");
        printf("You can issue it directly from Library Management.\n");
        return;
    }

    Reservation *current = front;

    while (current != NULL)
    {
        if (current->studentID == studentID &&
            current->bookID == bookID)
        {
            printf("This student already has a pending reservation for this book!\n");
            return;
        }

        current = current->next;
    }

    Reservation *newNode = malloc(sizeof(Reservation));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->reservationID = nextReservationID++;
    newNode->studentID = studentID;
    newNode->bookID = bookID;
    newNode->arrivalSequence = nextArrivalSequence++;
    newNode->next = NULL;

    if (rear == NULL)
        front = rear = newNode;
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    reservation_save_data();

    printf("\nReservation created successfully!\n");
    printf("Reservation ID: %d\n", newNode->reservationID);
    printf("Student ID: %d\n", studentID);
    printf("Book ID: %d\n", bookID);
}

/* Display pending reservations */
void reservation_display(void)
{
    print_banner("PENDING RESERVATIONS");

    if (front == NULL)
    {
        printf("No pending reservations found.\n");
        return;
    }

    printf("\nID\tStudent ID\tBook ID\tArrival Order\n");
    printf("------------------------------------------------\n");

    Reservation *current = front;

    while (current != NULL)
    {
        printf("%d\t%d\t\t%d\t%ld\n",
               current->reservationID,
               current->studentID,
               current->bookID,
               current->arrivalSequence);

        current = current->next;
    }
}

/* Process the oldest reservation */
void reservation_process(void)
{
    print_banner("PROCESS RESERVATION");

    if (front == NULL)
    {
        printf("No pending reservations!\n");
        return;
    }

    Book *book = library_find_book_by_id(front->bookID);

    if (book == NULL)
    {
        printf("Reserved book no longer exists!\n");
        return;
    }

    if (book->availableCopies <= 0)
    {
        printf("The oldest reserved book is still unavailable.\n");
        return;
    }

    StatusCode result = library_issue_copy(front->bookID);

    if (result != STATUS_SUCCESS)
    {
        printf("Unable to process reservation.\n");
        return;
    }

    Reservation *temp = front;

    printf("\nReservation processed successfully!\n");
    printf("Reservation ID: %d\n", temp->reservationID);
    printf("Student ID: %d\n", temp->studentID);
    printf("Book ID: %d\n", temp->bookID);

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);

    reservation_save_data();
}

/* Reservation menu */
void reservation_menu(void)
{
    int choice;

    if (!dataLoaded)
    {
        reservation_load_data();
        dataLoaded = true;
    }

    do
    {
        print_banner("BOOK RESERVATION MANAGEMENT");

        printf("1. Add Reservation\n");
        printf("2. Process Reservation\n");
        printf("3. Display Reservations\n");
        printf("0. Back to Main Menu\n");

        if (!safe_read_int("\nEnter choice: ", &choice))
        {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                reservation_add();
                break;

            case 2:
                reservation_process();
                break;

            case 3:
                reservation_display();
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