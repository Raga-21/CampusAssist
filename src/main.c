#include <stdio.h>
#include "common.h"
#include "student.h"
#include "library.h"
#include "reservation.h"
#include "complaint.h"
#include "utils.h"

int main(void)
{
    int choice=-1;

    student_load_data();
    library_load_data();
    reservation_init();

    do
    {
        print_banner("CAMPUS ASSIST - CAMPUS MANAGEMENT SYSTEM");

        printf("1. Student Management\n");
        printf("2. Library Management\n");
        printf("3. Book Reservations\n");
        printf("4. Maintenance Complaints\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (!safe_read_int("", &choice))
        {
            printf("Invalid input! Please enter a number.\n");
            pause_console();
            continue;
        }

        switch (choice)
        {
            case 1:
                student_menu();
                break;

            case 2:
                library_menu();
                break;

            case 3:
                reservation_menu();
                break;

             case 4:
                 complaint_menu();
                 break;

            case 0:
                printf("\nThank you for using CampusAssist!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    reservation_free_all();
library_free_all();
complaint_free_all();

return 0;
}