
#include <stdio.h>
#include <string.h>

#define MAX 100
#define MAX_RECORDS 500

// Structure for books
struct Book {
    int id;
    char title[50];
    char author[50];
    int total;
    int available;
};

// Structure for students
struct Student {
    int id;
    char name[50];
};

// Structure for borrowing records
struct Borrow {
    int bookId;
    int studentId;
    int active;
};

// Structure for reservations
struct Reservation {
    int bookId;
    int studentId;
};

// Structure for complaints
struct Complaint {
    int studentId;
    char message[100];
};

struct Book books[MAX];
struct Student students[MAX];
struct Borrow borrows[MAX_RECORDS];
struct Reservation reservations[MAX_RECORDS];
struct Complaint complaints[MAX_RECORDS];

int bookCount = 0, studentCount = 0;
int borrowCount = 0, reservationCount = 0;
int complaintCount = 0;

// Input functions
void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int readInt() {
    int n;
    while (scanf("%d", &n) != 1) {
        printf("Enter a valid number: ");
        clearInput();
    }
    clearInput();
    return n;
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Find book using ID
int findBook(int id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id)
            return i;
    }
    return -1;
}

// Find student using ID
int findStudent(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

// Check active borrowing count
int issuedCount(int id) {
    int count = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (borrows[i].bookId == id && borrows[i].active)
            count++;
    }
    return count;
}

// Add a borrowing record
int addBorrow(int bookId, int studentId) {
    for (int i = 0; i < borrowCount; i++) {
        if (!borrows[i].active) {
            borrows[i].bookId = bookId;
            borrows[i].studentId = studentId;
            borrows[i].active = 1;
            return 1;
        }
    }

    if (borrowCount >= MAX_RECORDS)
        return 0;

    borrows[borrowCount].bookId = bookId;
    borrows[borrowCount].studentId = studentId;
    borrows[borrowCount].active = 1;
    borrowCount++;
    return 1;
}

// Check whether a book has reservations
int hasReservation(int bookId) {
    for (int i = 0; i < reservationCount; i++) {
        if (reservations[i].bookId == bookId)
            return 1;
    }
    return 0;
}

// Add a new book
void addBook() {
    int id;

    if (bookCount >= MAX) {
        printf("Book storage is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    id = readInt();

    if (findBook(id) != -1) {
        printf("Book ID already exists!\n");
        return;
    }

    books[bookCount].id = id;

    printf("Enter Book Title: ");
    readLine(books[bookCount].title, 50);

    printf("Enter Author Name: ");
    readLine(books[bookCount].author, 50);

    printf("Enter Total Copies: ");
    books[bookCount].total = readInt();

    if (books[bookCount].total <= 0) {
        printf("Copies must be greater than zero!\n");
        return;
    }

    books[bookCount].available = books[bookCount].total;
    bookCount++;

    printf("Book added successfully!\n");
}

// Update book details
void updateBook() {
    int id, pos, newTotal;

    printf("Enter Book ID: ");
    id = readInt();

    pos = findBook(id);

    if (pos == -1) {
        printf("Book not found!\n");
        return;
    }

    printf("Enter New Title: ");
    readLine(books[pos].title, 50);

    printf("Enter New Author: ");
    readLine(books[pos].author, 50);

    printf("Enter New Total Copies: ");
    newTotal = readInt();

    if (newTotal < issuedCount(id) || newTotal <= 0) {
        printf("Invalid total copies! Some copies are already issued.\n");
        return;
    }

    books[pos].total = newTotal;
    books[pos].available = newTotal - issuedCount(id);

    printf("Book updated successfully!\n");
}

// Delete a book
void deleteBook() {
    int id, pos;

    printf("Enter Book ID: ");
    id = readInt();

    pos = findBook(id);

    if (pos == -1) {
        printf("Book not found!\n");
        return;
    }

    if (issuedCount(id) > 0 || hasReservation(id)) {
        printf("Cannot delete! Active borrowing or reservation exists.\n");
        return;
    }

    for (int i = pos; i < bookCount - 1; i++)
        books[i] = books[i + 1];

    bookCount--;

    printf("Book deleted successfully!\n");
}

// Display all books
void displayBooks() {
    if (bookCount == 0) {
        printf("No books available!\n");
        return;
    }

    printf("\nID\tTitle\t\tAuthor\t\tTotal\tAvailable\n");

    for (int i = 0; i < bookCount; i++) {
        printf("%d\t%s\t\t%s\t\t%d\t%d\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].total,
               books[i].available);
    }
}

// Search book using ID or title
void searchBook() {
    int choice, id, found = 0;
    char title[50];

    printf("1. Search by ID\n");
    printf("2. Search by Title\n");
    printf("Enter choice: ");
    choice = readInt();

    if (choice == 1) {
        printf("Enter Book ID: ");
        id = readInt();

        int pos = findBook(id);

        if (pos != -1) {
            printf("Title: %s\n", books[pos].title);
            printf("Author: %s\n", books[pos].author);
            printf("Total Copies: %d\n", books[pos].total);
            printf("Available Copies: %d\n", books[pos].available);
        } else {
            printf("Book not found!\n");
        }
    }
    else if (choice == 2) {
        printf("Enter Book Title: ");
        readLine(title, 50);

        for (int i = 0; i < bookCount; i++) {
            if (strcmp(books[i].title, title) == 0) {
                printf("ID: %d | Title: %s | Author: %s\n",
                       books[i].id, books[i].title, books[i].author);
                printf("Total: %d | Available: %d\n",
                       books[i].total, books[i].available);
                found = 1;
            }
        }

        if (!found)
            printf("Book not found!\n");
    }
    else {
        printf("Invalid choice!\n");
    }
}

// Register a student
void addStudent() {
    int id;

    if (studentCount >= MAX) {
        printf("Student storage is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    id = readInt();

    if (findStudent(id) != -1) {
        printf("Student ID already exists!\n");
        return;
    }

    students[studentCount].id = id;

    printf("Enter Student Name: ");
    readLine(students[studentCount].name, 50);

    studentCount++;

    printf("Student registered successfully!\n");
}

// Display students
void displayStudents() {
    if (studentCount == 0) {
        printf("No students registered!\n");
        return;
    }

    printf("\nStudent ID\tStudent Name\n");

    for (int i = 0; i < studentCount; i++) {
        printf("%d\t\t%s\n",
               students[i].id, students[i].name);
    }
}

// Issue a book
void issueBook() {
    int bookId, studentId;
    int b, s;

    printf("Enter Book ID: ");
    bookId = readInt();

    printf("Enter Student ID: ");
    studentId = readInt();

    b = findBook(bookId);
    s = findStudent(studentId);

    if (b == -1 || s == -1) {
        printf("Invalid Book ID or Student ID!\n");
        return;
    }

    if (books[b].available <= 0) {
        printf("Book is not available! Please reserve it.\n");
        return;
    }

    if (hasReservation(bookId)) {
        printf("A student is already waiting for this book.\n");
        return;
    }

    if (!addBorrow(bookId, studentId)) {
        printf("Borrowing record storage is full!\n");
        return;
    }

    books[b].available--;

    printf("Book issued successfully to %s!\n",
           students[s].name);
}

// Reserve a book
void reserveBook() {
    int bookId, studentId;
    int b, s;

    if (reservationCount >= MAX_RECORDS) {
        printf("Reservation storage is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    bookId = readInt();

    printf("Enter Student ID: ");
    studentId = readInt();

    b = findBook(bookId);
    s = findStudent(studentId);

    if (b == -1 || s == -1) {
        printf("Invalid Book ID or Student ID!\n");
        return;
    }

    if (books[b].available > 0 && !hasReservation(bookId)) {
        printf("Book is available. You can issue it directly.\n");
        return;
    }

    for (int i = 0; i < reservationCount; i++) {
        if (reservations[i].bookId == bookId &&
            reservations[i].studentId == studentId) {
            printf("Already reserved!\n");
            return;
        }
    }

    reservations[reservationCount].bookId = bookId;
    reservations[reservationCount].studentId = studentId;
    reservationCount++;

    printf("Book reserved successfully!\n");
}

// Return a book
void returnBook() {
    int bookId, studentId, b;
    int found = 0;

    printf("Enter Book ID: ");
    bookId = readInt();

    printf("Enter Student ID: ");
    studentId = readInt();

    b = findBook(bookId);

    if (b == -1) {
        printf("Book not found!\n");
        return;
    }

    for (int i = 0; i < borrowCount; i++) {
        if (borrows[i].bookId == bookId &&
            borrows[i].studentId == studentId &&
            borrows[i].active) {

            borrows[i].active = 0;
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No active borrowing record found!\n");
        return;
    }

    // Give returned copy to the first waiting student
    int r = -1;

    for (int i = 0; i < reservationCount; i++) {
        if (reservations[i].bookId == bookId) {
            r = i;
            break;
        }
    }

    if (r != -1) {
        int waitingStudent = reservations[r].studentId;

        if (addBorrow(bookId, waitingStudent)) {
            printf("Book returned and automatically issued to ");
            int s = findStudent(waitingStudent);
            if (s != -1)
                printf("%s", students[s].name);
            printf(" (Student ID: %d)\n", waitingStudent);

            // Remove fulfilled reservation
            for (int i = r; i < reservationCount - 1; i++)
                reservations[i] = reservations[i + 1];

            reservationCount--;
            // Available copies remain unchanged.
        }
        else {
            books[b].available++;
            printf("Book returned. Reservation remains pending.\n");
        }
    }
    else {
        books[b].available++;
        printf("Book returned successfully!\n");
    }
}

// Display borrowing records
void displayBorrows() {
    int found = 0;

    printf("\n--- Borrowing Records ---\n");

    for (int i = 0; i < borrowCount; i++) {
        if (borrows[i].active) {
            printf("Book ID: %d | Student ID: %d\n",
                   borrows[i].bookId, borrows[i].studentId);
            found = 1;
        }
    }

    if (!found)
        printf("No active borrowing records!\n");
}

// Register a complaint
void addComplaint() {
    int id, s;

    if (complaintCount >= MAX_RECORDS) {
        printf("Complaint storage is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    id = readInt();

    s = findStudent(id);

    if (s == -1) {
        printf("Student is not registered!\n");
        return;
    }

    complaints[complaintCount].studentId = id;

    printf("Enter Complaint: ");
    readLine(complaints[complaintCount].message, 100);

    complaintCount++;

    printf("Complaint submitted successfully!\n");
}

// Display complaints
void displayComplaints() {
    if (complaintCount == 0) {
        printf("No complaints found!\n");
        return;
    }

    printf("\n--- Student Complaints ---\n");

    for (int i = 0; i < complaintCount; i++) {
        int s = findStudent(complaints[i].studentId);

        printf("Student ID: %d | Student: %s\n",
               complaints[i].studentId,
               s != -1 ? students[s].name : "Unknown");

        printf("Complaint: %s\n", complaints[i].message);
    }
}

// Main function
int main() {
    int choice;

    do {
        printf("\n========== LIBRARY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Book\n");
        printf("2. Update Book\n");
        printf("3. Delete Book\n");
        printf("4. Display Books\n");
        printf("5. Search Book\n");
        printf("6. Register Student\n");
        printf("7. Display Students\n");
        printf("8. Issue Book\n");
        printf("9. Return Book\n");
        printf("10. Reserve Book\n");
        printf("11. Display Borrowing Records\n");
        printf("12. Submit Complaint\n");
        printf("13. Display Complaints\n");
        printf("14. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1: addBook(); break;
            case 2: updateBook(); break;
            case 3: deleteBook(); break;
            case 4: displayBooks(); break;
            case 5: searchBook(); break;
            case 6: addStudent(); break;
            case 7: displayStudents(); break;
            case 8: issueBook(); break;
            case 9: returnBook(); break;
            case 10: reserveBook(); break;
            case 11: displayBorrows(); break;
            case 12: addComplaint(); break;
            case 13: displayComplaints(); break;
            case 14: printf("Thank you for using the Library System!\n");
                     break;
            default: printf("Invalid choice! Try again.\n");
        }

    } while (choice != 14);

    return 0;
}

