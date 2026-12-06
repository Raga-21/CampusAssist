#ifndef COMPLAINT_H
#define COMPLAINT_H

#include "common.h"

typedef enum {
    COMPLAINT_PENDING = 0,
    COMPLAINT_IN_PROGRESS,
    COMPLAINT_RESOLVED
} ComplaintStatus;

typedef enum {
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH,
    PRIORITY_CRITICAL
} ComplaintPriority;

typedef struct Complaint {
    int complaintID;
    int studentID;
    char description[MAX_DESC_LEN];
    ComplaintStatus status;
    ComplaintPriority priority;
    long arrivalSequence;
    struct Complaint *next;
} Complaint;

void complaint_menu(void);
void complaint_register(void);
void complaint_display_all(void);
void complaint_search(void);
void complaint_update_status(void);
void complaint_process_next(void);

void save_complaints(void);
void load_complaints(void);
void complaint_free_all(void);

#endif