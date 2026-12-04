#include "complaint.h"
#include "utils.h"
#include "student.h"

static Complaint *complaintHead = NULL;
static int complaintsLoaded = 0;
static int nextComplaintID = 1;
static long arrivalCounter = 0;

/* Structure used for binary file storage */
typedef struct
{
    int complaintID;
    int studentID;
    char description[MAX_DESC_LEN];
    int status;
    int priority;
    long arrivalSequence;
} ComplaintFileRecord;

/* Find complaint using ID */
static Complaint *find_complaint(int id)
{
    Complaint *current = complaintHead;

    while (current != NULL)
    {
        if (current->complaintID == id)
            return current;

        current = current->next;
    }

    return NULL;
}

/* Display priority */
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

        case PRIORITY_CRITICAL:
            printf("Critical");
            break;

        default:
            printf("Unknown");
    }
}

/* Display status */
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

/* Save complaints */
void save_complaints(void)
{
    FILE *fp = fopen("data/complaints.dat", "wb");

    if (fp == NULL)
    {
        printf("Error saving complaints!\n");
        return;
    }

    int count = 0;
    Complaint *current = complaintHead;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1)
    {
        printf("Error writing complaint data!\n");
        fclose(fp);
        return;
    }

    current = complaintHead;

    while (current != NULL)
    {
        ComplaintFileRecord record;

        record.complaintID = current->complaintID;
        record.studentID = current->studentID;

        strcpy(record.description, current->description);

        record.status = current->status;
        record.priority = current->priority;
        record.arrivalSequence = current->arrivalSequence;

        if (fwrite(&record, sizeof(record), 1, fp) != 1)
        {
            printf("Error writing complaint record!\n");
            fclose(fp);
            return;
        }

        current = current->next;
    }

    if (fclose(fp) != 0)
    {
        printf("Error closing complaint file!\n");
        return;
    }

    printf("Complaints saved successfully!\n");
}

/* Load complaints */
void load_complaints(void)
{
    if (complaintsLoaded)
        return;

    complaintsLoaded = 1;

    FILE *fp = fopen("data/complaints.dat", "rb");

    if (fp == NULL)
        return;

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

        if (fread(&record, sizeof(record), 1, fp) != 1)
            break;

        if (record.complaintID <= 0 ||
            record.studentID <= 0 ||
            record.description[MAX_DESC_LEN - 1] != '\0' ||
            record.status < COMPLAINT_PENDING ||
            record.status > COMPLAINT_RESOLVED ||
            record.priority < PRIORITY_LOW ||
            record.priority > PRIORITY_CRITICAL ||
            record.arrivalSequence <= 0)
        {
            continue;
        }

        Complaint *newComplaint = malloc(sizeof(Complaint));

        if (newComplaint == NULL)
            break;

        newComplaint->complaintID = record.complaintID;
        newComplaint->studentID = record.studentID;

        strcpy(newComplaint->description, record.description);

        newComplaint->status = (ComplaintStatus)record.status;
        newComplaint->priority = (ComplaintPriority)record.priority;
        newComplaint->arrivalSequence = record.arrivalSequence;

        newComplaint->next = NULL;

        if (complaintHead == NULL)
        {
            complaintHead = newComplaint;
        }
        else
        {
            Complaint *temp = complaintHead;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newComplaint;
        }

        if (record.complaintID >= nextComplaintID)
            nextComplaintID = record.complaintID + 1;

        if (record.arrivalSequence > arrivalCounter)
            arrivalCounter = record.arrivalSequence;
    }

    fclose(fp);
}

/* Register a complaint */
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
            printf("Student does not exist!\n");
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

    while (1)
    {
        printf("\n1. Low\n");
        printf("2. Medium\n");
        printf("3. High\n");
        printf("4. Critical\n");

        if (!safe_read_int("Select Priority: ", &priority) ||
            priority < 1 || priority > 4)
        {
            printf("Invalid priority!\n");
            continue;
        }

        break;
    }

    newComplaint->complaintID = nextComplaintID;
    newComplaint->priority = (ComplaintPriority)priority;
    newComplaint->status = COMPLAINT_PENDING;
    newComplaint->arrivalSequence = arrivalCounter + 1;
    newComplaint->next = NULL;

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

    nextComplaintID++;
    arrivalCounter++;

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

/* Search complaints */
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

    printf("\nCurrent Status: ");
    display_status(current->status);
    printf("\n");

    if (current->status == COMPLAINT_RESOLVED)
    {
        printf("Complaint is already resolved.\n");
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

    if (current->status == COMPLAINT_IN_PROGRESS &&
        newStatus == COMPLAINT_PENDING)
    {
        printf("Cannot reset an in-progress complaint to Pending.\n");
        return;
    }

    current->status = newStatus;

    save_complaints();

    printf("Complaint status updated successfully!\n");
}

/* Process highest-priority pending complaint.
   FIFO is maintained for equal priorities. */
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
    }

    if (selected == NULL)
    {
        printf("\nNo pending complaints to process.\n");
        return;
    }

    selected->status = COMPLAINT_IN_PROGRESS;

    save_complaints();

    printf("\nNext complaint selected successfully!\n");

    display_complaint(selected);
}

/* Complaint menu */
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
            printf("Invalid input!\n");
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
                printf("Invalid choice!\n");
        }

        if (choice != 6)
            pause_console();

    } while (choice != 6);
}

/* Free allocated memory */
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
}