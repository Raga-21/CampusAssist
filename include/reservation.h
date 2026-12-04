#ifndef RESERVATION_H
#define RESERVATION_H

#include "common.h"

typedef struct Reservation {
    int reservationID;
    int studentID;
    int bookID;
    long arrivalSequence;
    struct Reservation *next;
} Reservation;

void reservation_init(void);
void reservation_menu(void);
void reservation_add(void);
void reservation_cancel(void);
void reservation_process(void);
void reservation_display(void);
void reservation_process_for_book(int bookID);
void reservation_free_all(void);

#endif