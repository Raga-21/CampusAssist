# CampusAssist – Campus Management System

A C-based Campus Management System that integrates student management, library management, book reservations, and maintenance complaint handling.

## 1. Project Overview

CampusAssist is a menu-driven application developed to simplify and manage various campus activities.

The system provides an integrated platform for maintaining student records, managing library books, handling book borrowing and reservations, and processing maintenance complaints.

The project demonstrates the practical application of data structures, algorithms, file handling, and modular programming using the C language.

## 2. Team Members and Contributions

| Sl. No. | Team Member | USN | Contribution |
|---|---|---|---|
| 1 | Ragashree CR | 2102508106 | Student Management, Module Integration and Testing |
| 2 | R. Grishma Singh | 2102508105 | Library Management |
| 3 | Pragathi BN | 2102508101 | Maintenance Complaint Management |

The project was developed collaboratively. Individual modules were integrated and modified to function together as a complete Campus Management System.

## 3. Objectives

- To simplify student record management.
- To maintain library book and borrowing records.
- To manage book reservations through waiting lists.
- To handle campus maintenance complaints based on priority.
- To implement suitable data structures for efficient operations.
- To maintain records using file handling.

## 4. Features and Modules

### 4.1 Student Management

- Register new students.
- Update existing student details.
- Remove student records.
- Display student information.
- Search students using unique student IDs.
- Sort students by name, department, and GPA.

### 4.2 Library Management

- Add new books.
- Update and remove book records.
- Display the book catalogue.
- Search books by book ID or title.
- Maintain total and available book copies.
- Issue books to registered students.
- Process book returns.
- Maintain borrowing records.

### 4.3 Book Reservation Management

- Reserve books that are currently unavailable.
- Maintain a first-come, first-served waiting list.
- Process reservations when books are returned.
- Cancel reservations.
- Display the waiting list for selected books.
- Maintain reservation records.

### 4.4 Maintenance Complaint Management

- Submit maintenance complaints.
- Assign priorities:
  - Critical
  - High
  - Medium
  - Low
- Process complaints according to priority.
- Maintain complaint statuses:
  - Pending
  - In Progress
  - Resolved
- Search and track complaint status.
- Process complaints in FIFO order when priorities are equal.
 
## 5. Data Structures Used

| Module | Data Structure | Application | Time Complexity |
|---|---|---|---|
| Student Management | AVL Tree | Student insertion, deletion and ID searching | O(log n) |
| Student Management | Dynamic Array | Sorting student records by name, department and GPA | Depends on sorting algorithm |
| Library Management | Structures | Organizing book and borrowing records | Depends on operation |
| Book Reservations | Linked-List-Based FIFO Queue | Managing reservations in arrival order | O(1) enqueue/dequeue |
| Complaint Management | Linked List with Priority-Based Selection | Processing complaints by priority and FIFO order | O(n) selection |

These data structures are used to organize records and support the operations performed by the different modules.

## 6. Technologies Used

- Programming Language: C
- Compiler: GCC
- IDE: Visual Studio Code
- Version Control: Git
- Repository Hosting: GitHub

## 7. Project Structure

```text
CampusAssist/
│
├── data/          # Data storage files
│
├── include/       # Header files
│
├── src/           # C source files
│
├── test/          # Test files
│
├── .gitignore
│
└── README.md
```

## 8. Compilation and Execution

### Prerequisites

- GCC compiler
- Visual Studio Code or another C development environment
- Windows, Linux, or another GCC-supported operating system

### Compilation

Open the terminal in the project root directory and execute:

```bash
gcc -std=c99 -Wall -Wextra -Iinclude src/main.c src/student.c src/library.c src/reservation.c src/complaint.c src/utils.c -o CampusAssist.exe
```

### Execution on Windows PowerShell

```powershell
.\CampusAssist.exe
```

## 9. Data Persistence

CampusAssist uses file handling to preserve application records.

Stored information can be loaded when the application starts and saved so that records remain available after the program is closed and reopened.

## 10. Conclusion

CampusAssist demonstrates how data structures and algorithms can be applied to solve practical campus management problems.

By integrating student management, library operations, book reservations, and maintenance complaint handling into one application, the project provides an example of modular system development using the C programming language.
