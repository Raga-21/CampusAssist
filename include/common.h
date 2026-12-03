#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>

#define MAX_NAME_LEN 64
#define MAX_DEPT_LEN 32
#define MAX_TITLE_LEN 64
#define MAX_AUTHOR_LEN 64
#define MAX_DESC_LEN 256
#define DATE_STR_LEN 16

#define MAX_BORROW_LIMIT 3
#define MIN_GPA 0.0f
#define MAX_GPA 10.0f

typedef enum {
    STATUS_SUCCESS = 0,
    ERR_NOT_FOUND,
    ERR_DUPLICATE,
    ERR_OUT_OF_STOCK,
    ERR_ACTIVE_DEPENDENCY,
    ERR_INVALID_INPUT,
    ERR_MEMORY,
    ERR_FILE_IO
} StatusCode;

typedef struct {
    int nextTransactionID;
    int nextReservationID;
    int nextComplaintID;
    long nextArrivalSequence;
} SystemCounters;

#endif