#include "common.h"
#include "complaint.h"
#include "utils.h"
#include "student.h"

static Complaint *complaintHead = NULL;
static int complaintsLoaded = 0;
void load_complaints(void)
{
    if (complaintsLoaded)
        return;

    complaintsLoaded = 1;
    FILE *fp = fopen("data/complaints.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    int count;

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > 10000)
    {
        fclose(fp);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        ComplaintFileRecord record;

        if (fread(&record, sizeof(ComplaintFileRecord), 1, fp) != 1)
            break;

        Complaint *newComplaint = malloc(sizeof(Complaint));

        if (newComplaint == NULL)
            break;

        newComplaint->complaintID = record.complaintID;
        newComplaint->studentID = record.studentID;
        strcpy(newComplaint->description, record.description);
        newComplaint->status = record.status;
        newComplaint->priority = record.priority;
        newComplaint->arrivalSequence = record.arrivalSequence;
        newComplaint->next = NULL;

        if (head == NULL)
        {
            head = newComplaint;
        }
        else
        {
            Complaint *temp = head;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newComplaint;
        }
    }

    fclose(fp);
}
static int nextComplaintID = 1;
static long arrivalCounter = 0;
static int complaintsLoaded = 0;

/* Find a complaint using its ID */
static Complaint *find_complaint(int id)
{typedef struct
{
    int complaintID;
    int studentID;
    char description[MAX_DESC_LEN];
    int status;
    int priority;
    long arrivalSequence;
} ComplaintFileRecord;
    Complaint *current = complaintHead;

    while (current != NULL)
    {
        if (current->complaintID == id)
            return current;

        current = current->next;
    }

    return NULL;
}
/* Structure used to save complaint data */
typedef struct
{
    int complaintID;
    int studentID;
    char description[MAX_DESC_LEN];
    int status;
    int priority;
    long arrivalSequence;
} ComplaintFileRecord;

/* Display priority as text */
static void display_priority(ComplaintPriority priority)
{
    switch (priority)
    {
        case PRIORITY_LOW:
            printf("Low");
            break;

        case PRIORITY_MEDIUM:
            printf("Medium");
            break;

        case PRIORITY_HIGH:
            printf("High");
            break;

        default:
            printf("Unknown");
    }
}

/* Display status as text */
static void display_status(ComplaintStatus status)
{
    switch (status)
    {
        case COMPLAINT_PENDING:
            printf("Pending");
            break;

        case COMPLAINT_IN_PROGRESS:
            printf("In Progress");
            break;

        case COMPLAINT_RESOLVED:
            printf("Resolved");
            break;

        default:
            printf("Unknown");
    }
}

/* Display one complaint */
static void display_complaint(Complaint *complaint)
{
    printf("\nComplaint ID: %d\n", complaint->complaintID);
    printf("Student ID: %d\n", complaint->studentID);
    printf("Description: %s\n", complaint->description);

    printf("Priority: ");
    display_priority(complaint->priority);

    printf("\nStatus: ");
    display_status(complaint->status);

    printf("\n-----------------------------\n");
}

    wh
/* Register a new complaint */
void complaint_register(void)

{
    Complaint *newComplaint = malloc(sizeof(Complaint));

    if (newComplaint == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    print_banner("REGISTER COMPLAINT");

    while (1)
    {
        if (!safe_read_int("Enter Student ID: ",
                           &newComplaint->studentID) ||
            newComplaint->studentID <= 0)
        {
            printf("Invalid Student ID!\n");
            continue;
        }

        if (!student_exists(newComplaint->studentID))
        {
            printf("Student does not exist! Try again.\n");
            continue;
        }

        break;
    }

    if (!safe_read_string("Enter Complaint Description: ",
                          newComplaint->description,
                          MAX_DESC_LEN))
    {
        printf("Invalid description!\n");
        free(newComplaint);
        return;
    }

    /* Reject an empty or whitespace-only description */
    int hasCharacter = 0;

    for (int i = 0; newComplaint->description[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)newComplaint->description[i]))
        {
            hasCharacter = 1;
            break;
        }
    }

    if (!hasCharacter)
    {
        printf("Description cannot be empty!\n");
        free(newComplaint);
        return;
    }

    int priority;
ile (1)
    {
        printf("\n1. Low\n");
        printf("2. Medium\n");
        printf("3. High\n");

        if (!safe_read_int("Select Priority: ", &priority) ||
            priority < 1 || priority > 3)
        {
            printf("Invalid priority! Try again.\n");
            continue;
        }

        break;
    }

    newComplaint->complaintID = nextComplaintID++;
    newComplaint->priority = (ComplaintPriority)priority;
    newComplaint->status = COMPLAINT_PENDING;
    newComplaint->arrivalSequence = ++arrivalCounter;
    newComplaint->next = NULL;

    /* Insert at the end of the linked list */
    if (complaintHead == NULL)
    {
        complaintHead = newComplaint;
    }
    else
    {
        Complaint *current = complaintHead;

        while (current->next != NULL)
            current = current->next;

        current->next = newComplaint;
    }

    printf("\nComplaint registered successfully!\n");
    printf("Complaint ID: %d\n", newComplaint->complaintID);
    save_complaints();
}

/* Display all complaints */
void complaint_display_all(void)
{
    Complaint *current = complaintHead;

    print_banner("ALL MAINTENANCE COMPLAINTS");

    if (current == NULL)
    {
        printf("No complaints registered yet.\n");
        return;
    }

    while (current != NULL)
    {
        display_complaint(current);
        current = current->next;
    }
}

/* Search by complaint ID or student ID */
void complaint_search(void)
{
    int choice;
    int id;
    int found = 0;

    printf("\n1. Search by Complaint ID\n");
    printf("2. Search by Student ID\n");

    if (!safe_read_int("Select search option: ", &choice) ||
        choice < 1 || choice > 2)
    {
        printf("Invalid choice!\n");
        return;
    }

    if (!safe_read_int("Enter ID: ", &id) || id <= 0)
    {
        printf("Invalid ID!\n");
        return;
    }

    if (choice == 1)
    {
        Complaint *current = find_complaint(id);

        if (current == NULL)
        {
            printf("Complaint not found!\n");
            return;
        }

        display_complaint(current);
        return;
    }

    Complaint *current = complaintHead;

    while (current != NULL)
    {
        if (current->studentID == id)
        {
            display_complaint(current);
            found = 1;
        }

        current = current->next;
    }

    if (!found)
        printf("No complaints found for this student.\n");
}

/* Update complaint status */
void complaint_update_status(void)
{
    int id;
    int choice;

    if (!safe_read_int("Enter Complaint ID: ", &id) || id <= 0)
    {
        printf("Invalid Complaint ID!\n");
        return;
    }

    Complaint *current = find_complaint(id);

    if (current == NULL)
    {
        printf("Complaint not found!\n");
        return;
    }

    printf("\nCurrent status: ");
    display_status(current->status);
    printf("\n");

    if (current->status == COMPLAINT_RESOLVED)
    {
        printf("This complaint is already resolved.\n");
        return;
    }

    printf("\n1. Pending\n");
    printf("2. In Progress\n");
    printf("3. Resolved\n");

    if (!safe_read_int("Select New Status: ", &choice) ||
        choice < 1 || choice > 3)
    {
        printf("Invalid status!\n");
        return;
    }

    ComplaintStatus newStatus = (ComplaintStatus)(choice - 1);

    /* Do not allow a processed complaint to become pending again */
    if (current->status == COMPLAINT_IN_PROGRESS &&
        newStatus == COMPLAINT_PENDING)
    {
        printf("An in-progress complaint cannot be reset to Pending.\n");
        return;
    }

    current->status = newStatus;
    save_complaints();

    printf("Complaint status updated successfully!\n");
}

/* Process the highest-priority pending complaint.
   Equal priorities are processed in arrival order (FIFO). */
void complaint_process_next(void)
{
    Complaint *current = complaintHead;
    Complaint *selected = NULL;

    while (current != NULL)
    {
        if (current->status == COMPLAINT_PENDING)
        {
            if (selected == NULL ||
                current->priority > selected->priority ||
                (current->priority == selected->priority &&
                 current->arrivalSequence < selected->arrivalSequence))
            {
                selected = current;
            }
        }
        current = current->next;
        save_complaints();
    }

    if (selected == NULL)
    {
        printf("\nNo pending complaints to process.\n");
        return;
    }

    selected->status = COMPLAINT_IN_PROGRESS;

    printf("\nNext complaint selected successfully!\n");
    display_complaint(selected);
}

/* Complaint management menu */
void complaint_menu(void)
{
    load_complaints();
    int choice;

    do
    {
        print_banner("MAINTENANCE COMPLAINT MANAGEMENT");

        printf("1. Register Complaint\n");
        printf("2. Display All Complaints\n");
        printf("3. Search Complaint\n");
        printf("4. Update Complaint Status\n");
        printf("5. Process Next Complaint\n");
        printf("6. Back to Main Menu\n");

        if (!safe_read_int("\nEnter your choice: ", &choice))
        {
            printf("Invalid input! Please enter a number.\n");
            pause_console();
            continue;
        }

        switch (choice)
        {
            case 1:
                complaint_register();
                break;

            case 2:
                complaint_display_all();
                break;

            case 3:
                complaint_search();
                break;

            case 4:
                complaint_update_status();
                break;

            case 5:
                complaint_process_next();
                break;

            case 6:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

        if (choice != 6)
            pause_console();

    } while (choice != 6);
}
/* Free all allocated complaint memory */
void complaint_free_all(void)
{
    Complaint *current = complaintHead;

    while (current != NULL)
    {
        Complaint *temp = current;
        current = current->next;
        free(temp);
    }

    complaintHead = NULL;
}void save_complaints(void)
{
    FILE *fp = fopen("data/complaints.dat", "wb");

    if (fp == NULL)
    {
        printf("Error saving complaints!\n");
        return;
    }

    int count = 0;
    Complaint *current = head;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    fwrite(&count, sizeof(int), 1, fp);

    current = head;

    while (current != NULL)
    {
        ComplaintFileRecord record;

        record.complaintID = current->complaintID;
        record.studentID = current->studentID;
        strcpy(record.description, current->description);
        record.status = current->status;
        record.priority = current->priority;
        record.arrivalSequence = current->arrivalSequence;

        fwrite(&record, sizeof(ComplaintFileRecord), 1, fp);

        current = current->next;
    }

    fclose(fp);
    printf("Complaints saved successfully!\n");
}