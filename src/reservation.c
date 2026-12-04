#include "reservation.h"
#include "student.h"
#include "library.h"
#include "utils.h"

static Reservation *front = NULL;
static Reservation *rear = NULL;

static int nextReservationID = 1;
static long nextArrivalSequence = 1;

static bool dataLoaded = false;

/* --------------------------------------------------
   SAVE RESERVATIONS
-------------------------------------------------- */

static bool reservation_save_data(void)
{
    FILE *file = fopen("data/reservations.txt", "w");

    if (file == NULL)
    {
        printf("Error opening reservation file for saving!\n");
        return false;
    }

    Reservation *current = front;
    bool success = true;

    while (current != NULL)
    {
        if (fprintf(file, "%d|%d|%d|%ld\n",
                    current->reservationID,
                    current->studentID,
                    current->bookID,
                    current->arrivalSequence) < 0)
        {
            success = false;
            break;
        }

        current = current->next;
    }

    if (fclose(file) != 0)
        success = false;

    if (!success)
        printf("Error writing reservation data!\n");

    return success;
}

/* --------------------------------------------------
   LOAD RESERVATIONS
-------------------------------------------------- */

static void reservation_load_data(void)
{
    FILE *file = fopen("data/reservations.txt", "r");

    if (file == NULL)
        return;

    char line[128];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        int id, studentID, bookID, consumed = 0;
        long sequence;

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

        bool duplicate = false;
        Reservation *check = front;

        while (check != NULL)
        {
            if (check->reservationID == id ||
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

        Reservation *newNode = malloc(sizeof(Reservation));

        if (newNode == NULL)
        {
            printf("Memory allocation failed while loading reservations!\n");
            break;
        }

        newNode->reservationID = id;
        newNode->studentID = studentID;
        newNode->bookID = bookID;
        newNode->arrivalSequence = sequence;
        newNode->next = NULL;

        /* Insert according to arrival sequence */
        if (front == NULL || sequence < front->arrivalSequence)
        {
            newNode->next = front;
            front = newNode;

            if (rear == NULL)
                rear = newNode;
        }
        else
        {
            Reservation *previous = NULL;
            Reservation *current = front;

            while (current != NULL &&
                   current->arrivalSequence <= sequence)
            {
                previous = current;
                current = current->next;
            }

            newNode->next = current;
            previous->next = newNode;

            if (current == NULL)
                rear = newNode;
        }

        if (id >= nextReservationID)
            nextReservationID = id + 1;

        if (sequence >= nextArrivalSequence)
            nextArrivalSequence = sequence + 1;
    }

    fclose(file);
}

/* --------------------------------------------------
   INITIALIZE RESERVATION MODULE
-------------------------------------------------- */

void reservation_init(void)
{
    if (dataLoaded)
        return;

    reservation_load_data();
    dataLoaded = true;
}

/* --------------------------------------------------
   REMOVE A RESERVATION
-------------------------------------------------- */

static void reservation_remove(
    Reservation *current,
    Reservation *previous)
{
    if (previous == NULL)
        front = current->next;
    else
        previous->next = current->next;

    if (current == rear)
        rear = previous;

    free(current);
}

/* --------------------------------------------------
   ADD RESERVATION
-------------------------------------------------- */

void reservation_add(void)
{
    int studentID, bookID;

    reservation_init();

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
            printf("This student already has a pending reservation!\n");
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

    newNode->reservationID = nextReservationID;
    newNode->studentID = studentID;
    newNode->bookID = bookID;
    newNode->arrivalSequence = nextArrivalSequence;
    newNode->next = NULL;

    if (rear == NULL)
        front = rear = newNode;
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    if (!reservation_save_data())
    {
        /* Undo the addition if saving fails */
        Reservation *previous = NULL;
        current = front;

        while (current != newNode)
        {
            previous = current;
            current = current->next;
        }

        reservation_remove(newNode, previous);
        printf("Reservation was not saved. Please try again.\n");
        return;
    }

    nextReservationID++;
    nextArrivalSequence++;

    printf("\nReservation created successfully!\n");
    printf("Reservation ID: %d\n", newNode->reservationID);
    printf("Student ID: %d\n", studentID);
    printf("Book ID: %d\n", bookID);
}

/* --------------------------------------------------
   CANCEL RESERVATION
-------------------------------------------------- */

void reservation_cancel(void)
{
    int id;

    reservation_init();

    print_banner("CANCEL RESERVATION");

    if (!safe_read_int("Enter Reservation ID: ", &id) || id <= 0)
    {
        printf("Invalid reservation ID!\n");
        return;
    }

    Reservation *current = front;
    Reservation *previous = NULL;

    while (current != NULL)
    {
        if (current->reservationID == id)
        {
            Reservation *next = current->next;

            reservation_remove(current, previous);

            if (!reservation_save_data())
            {
                printf("Warning: cancellation could not be saved to the file.\n");
            }
            else
            {
                printf("Reservation cancelled successfully!\n");
            }

            (void)next;
            return;
        }

        previous = current;
        current = current->next;
    }

    printf("Reservation not found!\n");
}

/* --------------------------------------------------
   DISPLAY WAITING LIST FOR A BOOK
-------------------------------------------------- */

void reservation_display(void)
{
    int bookID;
    bool found = false;

    reservation_init();

    print_banner("BOOK WAITING LIST");

    if (!safe_read_int("Enter Book ID: ", &bookID) || bookID <= 0)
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

    printf("\nWaiting List for: %s\n", book->title);
    printf("----------------------------------------------------------\n");
    printf("Position\tReservation ID\tStudent ID\n");
    printf("----------------------------------------------------------\n");

    Reservation *current = front;
    int position = 1;

    while (current != NULL)
    {
        if (current->bookID == bookID)
        {
            printf("%d\t\t%d\t\t%d\n",
                   position,
                   current->reservationID,
                   current->studentID);

            position++;
            found = true;
        }

        current = current->next;
    }

    if (!found)
        printf("No pending reservations for this book.\n");
}

/* --------------------------------------------------
   PROCESS RESERVATION FOR A PARTICULAR BOOK
-------------------------------------------------- */

void reservation_process_for_book(int bookID)
{
    reservation_init();

    Reservation *current = front;
    Reservation *previous = NULL;

    while (current != NULL)
    {
        if (current->bookID == bookID)
        {
            StatusCode result =
                library_issue_to_student(current->studentID, bookID);

            if (result == STATUS_SUCCESS)
            {
                printf("\nReservation fulfilled automatically!\n");
                printf("Reservation ID: %d\n", current->reservationID);
                printf("Student ID: %d\n", current->studentID);
                printf("Book ID: %d\n", bookID);

                reservation_remove(current, previous);
                reservation_save_data();
                return;
            }

            if (result == ERR_OUT_OF_STOCK)
                return;

            if (result == ERR_MEMORY)
            {
                printf("Memory error. Reservation retained.\n");
                return;
            }

            printf("Skipping ineligible reservation %d.\n",
                   current->reservationID);

            Reservation *next = current->next;
            reservation_remove(current, previous);
            current = next;

            continue;
        }

        previous = current;
        current = current->next;
    }

    reservation_save_data();
}

/* --------------------------------------------------
   PROCESS NEXT AVAILABLE RESERVATION
-------------------------------------------------- */

void reservation_process(void)
{
    reservation_init();

    print_banner("PROCESS RESERVATION");

    if (front == NULL)
    {
        printf("No pending reservations!\n");
        return;
    }

    Reservation *current = front;
    Reservation *previous = NULL;
    bool changed = false;

    while (current != NULL)
    {
        Book *book = library_find_book_by_id(current->bookID);

        if (book == NULL)
        {
            printf("Removing reservation for a deleted book.\n");

            Reservation *next = current->next;
            reservation_remove(current, previous);
            current = next;
            changed = true;
            continue;
        }

        if (book->availableCopies > 0)
        {
            StatusCode result =
                library_issue_to_student(current->studentID,
                                          current->bookID);

            if (result == STATUS_SUCCESS)
            {
                printf("\nReservation processed successfully!\n");
                printf("Reservation ID: %d\n", current->reservationID);
                printf("Student ID: %d\n", current->studentID);
                printf("Book ID: %d\n", current->bookID);

                reservation_remove(current, previous);
                reservation_save_data();
                return;
            }

            if (result == ERR_MEMORY)
            {
                printf("Memory allocation failed. Reservation retained.\n");

                if (changed)
                    reservation_save_data();

                return;
            }

            if (result == ERR_OUT_OF_STOCK)
            {
                previous = current;
                current = current->next;
                continue;
            }

            printf("Removing ineligible reservation %d.\n",
                   current->reservationID);

            Reservation *next = current->next;
            reservation_remove(current, previous);
            current = next;
            changed = true;
            continue;
        }

        previous = current;
        current = current->next;
    }

    if (changed)
        reservation_save_data();

    printf("No eligible reservations can currently be processed.\n");
}

/* --------------------------------------------------
   FREE MEMORY
-------------------------------------------------- */

void reservation_free_all(void)
{
    Reservation *current = front;

    while (current != NULL)
    {
        Reservation *next = current->next;
        free(current);
        current = next;
    }

    front = NULL;
    rear = NULL;
}

/* --------------------------------------------------
   RESERVATION MENU
-------------------------------------------------- */

void reservation_menu(void)
{
    int choice;

    reservation_init();

    do
    {
        print_banner("BOOK RESERVATION MANAGEMENT");

        printf("1. Add Reservation\n");
        printf("2. Process Reservation\n");
        printf("3. Display Book Waiting List\n");
        printf("4. Cancel Reservation\n");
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

            case 4:
                reservation_cancel();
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