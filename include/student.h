#ifndef STUDENT_H
#define STUDENT_H

#include "common.h"

typedef struct Student {
    int studentID;
    char name[MAX_NAME_LEN];
    char department[MAX_DEPT_LEN];
    float GPA;
    int height;
    struct Student *left;
    struct Student *right;
} Student;

void student_menu(void);
void student_register(void);
void student_display_all(void);
void student_search(void);
void student_search_by_name(void);
void student_search_by_department(void);
void student_update(void);
void student_delete(void);
void student_sort_by_name(void);
void student_sort_by_department(void);
void student_sort_by_gpa(void);
void student_load_data(void);
void student_save_data(void);
bool student_exists(int studentID);

#endif