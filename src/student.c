#include "student.h"
#include "utils.h"
#include <math.h>

static Student *root = NULL;

/* Get height of a node */
static int height(Student *node)
{
    return node == NULL ? 0 : node->height;
}

/* Find maximum of two values */
static int max(int a, int b)
{
    return (a > b) ? a : b;
}

/* Calculate balance factor */
static int get_balance(Student *node)
{
    return node == NULL ? 0 : height(node->left) - height(node->right);
}

/* Right rotation */
static Student *right_rotate(Student *y)
{
    Student *x = y->left;
    Student *temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

/* Left rotation */
static Student *left_rotate(Student *x)
{
    Student *y = x->right;
    Student *temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

/* Insert a student into AVL tree */
static Student *insert_student(Student *node, Student *new_student)
{
    if (node == NULL)
        return new_student;

    if (new_student->studentID < node->studentID)
        node->left = insert_student(node->left, new_student);
    else if (new_student->studentID > node->studentID)
        node->right = insert_student(node->right, new_student);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = get_balance(node);

    if (balance > 1 && new_student->studentID < node->left->studentID)
        return right_rotate(node);

    if (balance < -1 && new_student->studentID > node->right->studentID)
        return left_rotate(node);

    if (balance > 1 && new_student->studentID > node->left->studentID)
    {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    if (balance < -1 && new_student->studentID < node->right->studentID)
    {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

/* Search by student ID */
static Student *find_student(Student *node, int id)
{
    if (node == NULL || node->studentID == id)
        return node;

    if (id < node->studentID)
        return find_student(node->left, id);

    return find_student(node->right, id);
}

/* Check whether a student ID exists */
bool student_exists(int studentID)
{
    return find_student(root, studentID) != NULL;
}

/* Display records in ascending ID order */
static void display_inorder(Student *node)
{
    if (node == NULL)
        return;

    display_inorder(node->left);

    printf("\nID: %d", node->studentID);
    printf("\nName: %s", node->name);
    printf("\nDepartment: %s", node->department);
    printf("\nGPA: %.2f\n", node->GPA);

    display_inorder(node->right);
}

/* Find smallest node */
static Student *minimum_node(Student *node)
{
    Student *current = node;

    while (current->left != NULL)
        current = current->left;

    return current;
}

/* Delete a student */
static Student *delete_student_node(Student *node, int id)
{
    if (node == NULL)
        return node;

    if (id < node->studentID)
        node->left = delete_student_node(node->left, id);
    else if (id > node->studentID)
        node->right = delete_student_node(node->right, id);
    else
    {
        if (node->left == NULL || node->right == NULL)
        {
            Student *temp = node->left ? node->left : node->right;

            if (temp == NULL)
            {
                free(node);
                return NULL;
            }

            *node = *temp;
            free(temp);
        }
        else
        {
            Student *temp = minimum_node(node->right);

            node->studentID = temp->studentID;
            strcpy(node->name, temp->name);
            strcpy(node->department, temp->department);
            node->GPA = temp->GPA;

            node->right = delete_student_node(node->right, temp->studentID);
        }
    }

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = get_balance(node);

    if (balance > 1 && get_balance(node->left) >= 0)
        return right_rotate(node);

    if (balance > 1 && get_balance(node->left) < 0)
    {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    if (balance < -1 && get_balance(node->right) <= 0)
        return left_rotate(node);

    if (balance < -1 && get_balance(node->right) > 0)
    {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

/* Register student */
void student_register(void)
{
    Student *new_student = malloc(sizeof(Student));

    if (new_student == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    print_banner("STUDENT REGISTRATION");

    while (1)
    {
        if (!safe_read_int("Enter Student ID: ",
                           &new_student->studentID) ||
            new_student->studentID <= 0)
        {
            printf("Invalid ID! Enter a positive number.\n");
            continue;
        }

        if (find_student(root, new_student->studentID) != NULL)
        {
            printf("Student ID already exists! Try another ID.\n");
            continue;
        }

        break;
    }

int valid_name;

while (1)
{
    valid_name = 1;

    if (!safe_read_string("Enter Student Name: ",
                          new_student->name, MAX_NAME_LEN))
    {
        printf("Name cannot be empty. Try again.\n");
        continue;
    }

    for (int i = 0; new_student->name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)new_student->name[i]) &&
            new_student->name[i] != ' ')
        {
            valid_name = 0;
            break;
        }
    }

    if (valid_name)
        break;

    printf("Name must contain only letters and spaces. Try again.\n");
}

    const char *departments[] = {
        "CSE", "ECE", "EEE", "ME", "CE", "AIML", "ISE"
    };

    print_banner("AVAILABLE DEPARTMENTS");

    printf("1. CSE   - Computer Science and Engineering\n");
    printf("2. ECE   - Electronics and Communication Engineering\n");
    printf("3. EEE   - Electrical and Electronics Engineering\n");
    printf("4. ME    - Mechanical Engineering\n");
    printf("5. CE    - Civil Engineering\n");
    printf("6. AIML  - Artificial Intelligence and Machine Learning\n");
    printf("7. ISE   - Information Science and Engineering\n");

    int choice;

    while (1)
    {
        if (!safe_read_int("Select Department (1-7): ", &choice) ||
            choice < 1 || choice > 7)
        {
            printf("Invalid choice! Select between 1 and 7.\n");
            continue;
        }

        break;
    }

    strcpy(new_student->department, departments[choice - 1]);

    while (1)
    {
        if (!safe_read_float("Enter GPA (0-10): ", &new_student->GPA) ||
            new_student->GPA < MIN_GPA ||
            new_student->GPA > MAX_GPA)
        {
            printf("Invalid GPA! Enter a numeric value between 0 and 10.\n");
            continue;
        }

        break;
    }

    new_student->left = NULL;
    new_student->right = NULL;
    new_student->height = 1;

    root = insert_student(root, new_student);
    student_save_data();

    print_banner("REGISTRATION SUCCESSFUL");

    printf("Student ID : %d\n", new_student->studentID);
    printf("Name       : %s\n", new_student->name);
    printf("Department : %s\n", new_student->department);
    printf("GPA        : %.2f\n", new_student->GPA);
}

/* Display all students */
void student_display_all(void)
{
    if (root == NULL)
    {
        printf("\nNo student records found.\n");
        return;
    }

    print_banner("STUDENT RECORDS");
    display_inorder(root);
}

/* Search student */
void student_search(void)
{
    int id;

    if (!safe_read_int("\nEnter Student ID: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Student *student = find_student(root, id);

    if (student == NULL)
    {
        printf("Student not found!\n");
        return;
    }

    printf("\nStudent Found!\n");
    printf("ID: %d\n", student->studentID);
    printf("Name: %s\n", student->name);
    printf("Department: %s\n", student->department);
    printf("GPA: %.2f\n", student->GPA);
}
/* Compare two names without considering uppercase/lowercase */
static int names_equal_ignore_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* Search the AVL tree by name */
static void search_name_recursive(Student *node, const char *name, int *found)
{
    if (node == NULL)
        return;

    search_name_recursive(node->left, name, found);

    if (names_equal_ignore_case(node->name, name))
    {
        printf("%d | %s | %s | %.2f\n",
               node->studentID,
               node->name,
               node->department,
               node->GPA);

        *found = 1;
    }

    search_name_recursive(node->right, name, found);
}

/* Search AVL tree by department */
static void search_department_recursive(Student *node,
                                        const char *department,
                                        int *found)
{
    if (node == NULL)
        return;

    search_department_recursive(node->left, department, found);

    if (strcmp(node->department, department) == 0)
    {
        printf("%d | %s | %s | %.2f\n",
               node->studentID,
               node->name,
               node->department,
               node->GPA);

        *found = 1;
    }

    search_department_recursive(node->right, department, found);
}

void student_search_by_name(void)
{
    char name[MAX_NAME_LEN];
    int found = 0;

    if (!safe_read_string("Enter student name: ", name, sizeof(name)))
        return;

    printf("\n--- Search Results ---\n");

    search_name_recursive(root, name, &found);

    if (!found)
        printf("\nNo student found with that name!\n");
}

void student_search_by_department(void)
{
    char department[MAX_DEPT_LEN];
    int found = 0;

    const char *departments[] = {
        "CSE", "ECE", "EEE", "ME", "CE", "AIML", "ISE"
    };

    printf("\n--- Available Departments ---\n");

    for (int i = 0; i < 7; i++)
        printf("%d. %s\n", i + 1, departments[i]);

    int choice;

    if (!safe_read_int("Select department (1-7): ", &choice) ||
        choice < 1 || choice > 7)
    {
        printf("Invalid department choice!\n");
        return;
    }

    strcpy(department, departments[choice - 1]);

    printf("\n--- Students in %s ---\n", department);

    search_department_recursive(root, department, &found);

    if (!found)
        printf("No students found in this department!\n");
}

/* Update student */
void student_update(void)
{
    int id;

    if (!safe_read_int("\nEnter Student ID to update: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    Student *student = find_student(root, id);

    if (student == NULL)
    {
        printf("Student not found!\n");
        return;
    }

    printf("\nUpdating details for Student ID: %d\n", id);

    /* Validate name */
    int valid_name;

    while (1)
    {
        valid_name = 1;

        if (!safe_read_string("Enter New Name: ",
                              student->name, MAX_NAME_LEN))
        {
            printf("Name cannot be empty. Try again.\n");
            continue;
        }

        for (int i = 0; student->name[i] != '\0'; i++)
        {
            if (!isalpha((unsigned char)student->name[i]) &&
                student->name[i] != ' ')
            {
                valid_name = 0;
                break;
            }
        }

        if (valid_name)
            break;

        printf("Name must contain only letters and spaces.\n");
    }

    /* Display available departments */
    const char *departments[] = {
        "CSE", "ECE", "EEE", "ME", "CE", "AIML", "ISE"
    };

    print_banner("AVAILABLE DEPARTMENTS");

    printf("1. CSE  - Computer Science and Engineering\n");
    printf("2. ECE  - Electronics and Communication Engineering\n");
    printf("3. EEE  - Electrical and Electronics Engineering\n");
    printf("4. ME   - Mechanical Engineering\n");
    printf("5. CE   - Civil Engineering\n");
    printf("6. AIML - Artificial Intelligence and Machine Learning\n");
    printf("7. ISE  - Information Science and Engineering\n");

    int choice;

    while (1)
    {
        if (!safe_read_int("Select Department (1-7): ", &choice) ||
            choice < 1 || choice > 7)
        {
            printf("Invalid choice! Select between 1 and 7.\n");
            continue;
        }

        break;
    }

    strcpy(student->department, departments[choice - 1]);

    /* Validate GPA */
    while (1)
    {
        if (!safe_read_float("Enter New GPA (0-10): ", &student->GPA) ||
            student->GPA < MIN_GPA ||
            student->GPA > MAX_GPA)
        {
            printf("Invalid GPA! Enter a value between 0 and 10.\n");
            continue;
        }

        break;
    }

    printf("\nStudent details updated successfully!\n");
    student_save_data();
}
/* Delete student */
void student_delete(void)
{
    int id;

    if (!safe_read_int("\nEnter Student ID to delete: ", &id))
    {
        printf("Invalid ID!\n");
        return;
    }

    if (find_student(root, id) == NULL)
    {
        printf("Student not found!\n");
        return;
    }
root = delete_student_node(root, id);

student_save_data();

printf("\nStudent deleted successfully!\n");
}

/* Sorting by name */
static void sort_by_name(Student *node, Student **array, int *index)
{
    if (node == NULL)
        return;

    sort_by_name(node->left, array, index);
    array[(*index)++] = node;
    sort_by_name(node->right, array, index);
}
/* Count total students in AVL tree */
static int count_students(Student *node)
{
    if (node == NULL)
        return 0;

    return 1 + count_students(node->left)
             + count_students(node->right);
}

void student_sort_by_name(void)
{
    int count = count_students(root);

    if (count == 0)
    {
        printf("\nNo students available!\n");
        return;
    }

    Student **array = malloc(count * sizeof(Student *));

    if (array == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    int index = 0;
    sort_by_name(root, array, &index);

    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (strcmp(array[i]->name, array[j]->name) > 0)
            {
                Student *temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    printf("\n--- Students Sorted by Name ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d | %s | %s | %.2f\n",
               array[i]->studentID,
               array[i]->name,
               array[i]->department,
               array[i]->GPA);
    }

    free(array);
}
/* Sorting by department */
void student_sort_by_department(void)
{
    int count = count_students(root);

    if (count == 0)
    {
        printf("\nNo students available!\n");
        return;
    }

    Student **array = malloc(count * sizeof(Student *));

    if (array == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    int index = 0;
    sort_by_name(root, array, &index);

    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (strcmp(array[i]->department, array[j]->department) > 0)
            {
                Student *temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    printf("\n--- Students Sorted by Department ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d | %s | %s | %.2f\n",
               array[i]->studentID,
               array[i]->name,
               array[i]->department,
               array[i]->GPA);
    }

    free(array);
}
/* Sorting by GPA */
void student_sort_by_gpa(void)
{
    int count = count_students(root);

    if (count == 0)
    {
        printf("\nNo students available!\n");
        return;
    }

    Student **array = malloc(count * sizeof(Student *));

    if (array == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    int index = 0;
    sort_by_name(root, array, &index);

    /* Sort by GPA: highest to lowest */
    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (array[i]->GPA < array[j]->GPA)
            {
                Student *temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    printf("\n--- Students Sorted by GPA (Highest First) ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d | %s | %s | %.2f\n",
               array[i]->studentID,
               array[i]->name,
               array[i]->department,
               array[i]->GPA);
    }

    free(array);
}
/* Student menu */
void student_menu(void)
{
    int choice;

    do
    {
        print_banner("STUDENT MANAGEMENT");

        printf("1. Register Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Sort by Name\n");
        printf("7. Sort by Department\n");
        printf("8. Sort by GPA\n");
        printf("9. Search Student by Name\n");
        printf("10. Search Student by Department\n");
        printf("0. Back to Main Menu\n");

        if (!safe_read_int("\nEnter choice: ", &choice))
        {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice)
        {
            case 1: student_register(); break;
            case 2: student_display_all(); break;
            case 3: student_search(); break;
            case 4: student_update(); break;
            case 5: student_delete(); break;
            case 6: student_sort_by_name(); break;
            case 7: student_sort_by_department(); break;
            case 8: student_sort_by_gpa(); break;
            case 9: student_search_by_name(); break;
            case 10: student_search_by_department(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }

        if (choice != 0)
            pause_console();

    } while (choice != 0);
}
void student_save_data(void)
{
    FILE *file = fopen("data/students.txt", "w");

    if (file == NULL)
    {
        printf("Error saving student data!\n");
        return;
    }

    Student *stack[1000];
    int top = -1;
    Student *current = root;

    while (current != NULL || top != -1)
    {
        while (current != NULL)
        {
            stack[++top] = current;
            current = current->left;
        }

        current = stack[top--];

        fprintf(file, "%d|%s|%s|%.2f\n",
                current->studentID,
                current->name,
                current->department,
                current->GPA);

        current = current->right;
    }

    fclose(file);
}
void student_load_data(void)
{
    FILE *file = fopen("data/students.txt", "r");

    if (file == NULL)
        return;

    char line[256];
    int id;
    int consumed;
    char name[MAX_NAME_LEN];
    char department[MAX_DEPT_LEN];
    float gpa;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        consumed = 0;

        if (sscanf(line, "%d|%63[^|]|%31[^|]|%f%n",
                   &id, name, department, &gpa, &consumed) != 4)
            continue;

        char *remaining = line + consumed;

        while (isspace((unsigned char)*remaining))
            remaining++;

        if (*remaining != '\0')
            continue;

        if (id <= 0 || name[0] == '\0' ||
            department[0] == '\0' ||
            !isfinite(gpa) ||
            gpa < MIN_GPA || gpa > MAX_GPA)
            continue;

        if (find_student(root, id) != NULL)
            continue;

        Student *new_student = malloc(sizeof(Student));

        if (new_student == NULL)
            break;

        new_student->studentID = id;
        strcpy(new_student->name, name);
        strcpy(new_student->department, department);
        new_student->GPA = gpa;
        new_student->height = 1;
        new_student->left = NULL;
        new_student->right = NULL;

        root = insert_student(root, new_student);
    }

    fclose(file);
}