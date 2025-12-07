#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUD_FILE "students.dat"
#define TKT_FILE "tickets.dat"

// ------------------- STRUCTURES --------------------

typedef struct {
    int id;
    char name[50];
    char branch[20];
    char section[10];
    float cgpa;
    char phone[15];
    char password[20];
} Student;

typedef struct {
    int ticketId;
    int studentId;
    char message[200];
    char status[10];
} Ticket;

// ------------------- BASIC TOOLS --------------------

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseScreen() {
    printf("\nPress ENTER to continue...");
    clearInput();
}

// ------------------- LOGIN SYSTEM --------------------

int managementLogin() {
    char u[20], p[20];
    printf("----- MANAGEMENT LOGIN -----\n");
    printf("Username: ");
    scanf("%19s", u);
    printf("Password: ");
    scanf("%19s", p);

    return (strcmp(u, "admin") == 0 && strcmp(p, "admin123") == 0);
}

int studentLogin(int *outId) {
    int id;
    char pass[20];
    Student s;

    FILE *fp = fopen(STUD_FILE, "rb");
    if (!fp) {
        printf("\nStudent file missing.\n");
        pauseScreen();
        return 0;
    }

    printf("----- STUDENT LOGIN -----\n");
    printf("Student ID: ");
    scanf("%d", &id);
    printf("Password: ");
    scanf("%19s", pass);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == id && strcmp(s.password, pass) == 0) {
            fclose(fp);
            *outId = id;
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ------------------- MANAGEMENT FUNCTIONS --------------------

int idExists(int id) {
    Student s;
    FILE *fp = fopen(STUD_FILE, "rb");
    if (!fp) return 0;

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addStudent() {
    Student s;
    FILE *fp = fopen(STUD_FILE, "ab");
    if (!fp) {
        printf("\nError opening student file.\n");
        return;
    }

    printf("\n----- ADD STUDENT -----\n");

    printf("ID: ");
    scanf("%d", &s.id);
    clearInput();

    if (idExists(s.id)) {
        printf("\nError: ID already exists!\n");
        pauseScreen();
        return;
    }

    printf("Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Branch: ");
    fgets(s.branch, sizeof(s.branch), stdin);
    s.branch[strcspn(s.branch, "\n")] = 0;

    printf("Section: ");
    fgets(s.section, sizeof(s.section), stdin);
    s.section[strcspn(s.section, "\n")] = 0;

    printf("CGPA: ");
    scanf("%f", &s.cgpa);
    clearInput();

    printf("Phone: ");
    fgets(s.phone, sizeof(s.phone), stdin);
    s.phone[strcspn(s.phone, "\n")] = 0;

    snprintf(s.password, sizeof(s.password), "%d@pass", s.id);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf("\nStudent added.\nDefault password: %s\n", s.password);
    pauseScreen();
}

void displayAll() {
    Student s;
    FILE *fp = fopen(STUD_FILE, "rb");
    if (!fp) {
        printf("No data.\n");
        pauseScreen();
        return;
    }

    printf("\n----- ALL STUDENTS -----\n");
    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("\nID: %d\nName: %s\nBranch: %s\nSection: %s\nCGPA: %.2f\nPhone: %s\n",
               s.id, s.name, s.branch, s.section, s.cgpa, s.phone);
    }

    fclose(fp);
    pauseScreen();
}

void updateStudent() {
    int id, found = 0;
    Student s;

    FILE *fp = fopen(STUD_FILE, "rb+");
    if (!fp) {
        printf("\nError opening file.\n");
        return;
    }

    printf("\nEnter ID to update: ");
    scanf("%d", &id);
    clearInput();

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == id) {
            found = 1;

            printf("New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("New Branch: ");
            fgets(s.branch, sizeof(s.branch), stdin);
            s.branch[strcspn(s.branch, "\n")] = 0;

            printf("New Section: ");
            fgets(s.section, sizeof(s.section), stdin);
            s.section[strcspn(s.section, "\n")] = 0;

            printf("New CGPA: ");
            scanf("%f", &s.cgpa);
            clearInput();

            printf("New Phone: ");
            fgets(s.phone, sizeof(s.phone), stdin);
            s.phone[strcspn(s.phone, "\n")] = 0;

            fseek(fp, -sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);

            break;
        }
    }

    fclose(fp);

    printf(found ? "\nUpdated.\n" : "\nID not found.\n");
    pauseScreen();
}

void deleteStudent() {
    int id, found = 0;
    Student s;

    FILE *fp = fopen(STUD_FILE, "rb");
    FILE *tmp = fopen("tmp.dat", "wb");

    if (!fp || !tmp) {
        printf("\nFile error.\n");
        return;
    }

    printf("\nEnter ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == id) {
            found = 1;
            continue;
        }
        fwrite(&s, sizeof(Student), 1, tmp);
    }

    fclose(fp);
    fclose(tmp);

    remove(STUD_FILE);
    rename("tmp.dat", STUD_FILE);

    printf(found ? "Deleted.\n" : "ID not found.\n");

    pauseScreen();
}

void changeStudentId() {
    int oldId, newId;
    int found = 0;
    Student s;

    FILE *fp = fopen(STUD_FILE, "rb+");
    if (!fp) return;

    printf("\nEnter old ID: ");
    scanf("%d", &oldId);
    printf("Enter new ID: ");
    scanf("%d", &newId);

    if (idExists(newId)) {
        printf("\nNew ID already exists.\n");
        pauseScreen();
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == oldId) {
            s.id = newId;
            snprintf(s.password, sizeof(s.password), "%d@pass", s.id);
            fseek(fp, -sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            break;
        }
    }

    fclose(fp);
    printf(found ? "\nID changed.\n" : "\nOld ID not found.\n");
    pauseScreen();
}

// ------------------- TICKET FUNCTIONS --------------------

int nextTicketId() {
    Ticket t;
    int max = 0;

    FILE *fp = fopen(TKT_FILE, "rb");
    if (!fp) return 1;

    while (fread(&t, sizeof(Ticket), 1, fp)) {
        if (t.ticketId > max) max = t.ticketId;
    }

    fclose(fp);
    return max + 1;
}

void raiseTicket(int sid) {
    Ticket t;
    FILE *fp = fopen(TKT_FILE, "ab");
    if (!fp) return;

    t.ticketId = nextTicketId();
    t.studentId = sid;
    strcpy(t.status, "OPEN");

    printf("\nEnter your concern: ");
    clearInput();
    fgets(t.message, sizeof(t.message), stdin);
    t.message[strcspn(t.message, "\n")] = 0;

    fwrite(&t, sizeof(Ticket), 1, fp);

    fclose(fp);
    printf("\nTicket raised. ID: %d\n", t.ticketId);
    pauseScreen();
}

void viewTickets() {
    Ticket t;
    FILE *fp = fopen(TKT_FILE, "rb");

    if (!fp) {
        printf("No tickets.\n");
        pauseScreen();
        return;
    }

    printf("\n----- ALL TICKETS -----\n");
    while (fread(&t, sizeof(Ticket), 1, fp)) {
        printf("\nTicket ID: %d\nStudent ID: %d\nIssue: %s\nStatus: %s\n",
               t.ticketId, t.studentId, t.message, t.status);
    }

    fclose(fp);
    pauseScreen();
}

void closeTicket() {
    int tid, found = 0;
    Ticket t;

    FILE *fp = fopen(TKT_FILE, "rb");
    if (!fp) {
        printf("\nNo ticket file found.\n");
        pauseScreen();
        return;
    }

    FILE *tmp = fopen("tmp_tkt.dat", "wb");
    if (!tmp) {
        printf("\nError opening temp file.\n");
        fclose(fp);
        return;
    }

    printf("\nEnter Ticket ID to close: ");
    scanf("%d", &tid);

    while (fread(&t, sizeof(Ticket), 1, fp)) {
        if (t.ticketId == tid) {
            strcpy(t.status, "CLOSED");
            found = 1;
        }
        fwrite(&t, sizeof(Ticket), 1, tmp);
    }

    fclose(fp);
    fclose(tmp);

    remove(TKT_FILE);
    rename("tmp_tkt.dat", TKT_FILE);

    printf(found ? "\nTicket closed.\n" : "\nTicket not found.\n");
    pauseScreen();
}

// ------------------- STUDENT FUNCTIONS --------------------

void viewMyDetails(int sid) {
    Student s;
    FILE *fp = fopen(STUD_FILE, "rb");

    if (!fp) {
        printf("\nStudent file missing.\n");
        pauseScreen();
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == sid) {
            printf("\n----- MY DETAILS -----\n");
            printf("ID: %d\nName: %s\nBranch: %s\nSection: %s\nCGPA: %.2f\nPhone: %s\n",
                   s.id, s.name, s.branch, s.section, s.cgpa, s.phone);
            break;
        }
    }

    fclose(fp);
    pauseScreen();
}

void changePassword(int sid) {
    Student s;
    int found = 0;
    char newPass[20];

    FILE *fp = fopen(STUD_FILE, "rb+");
    if (!fp) return;

    printf("\nEnter new password: ");
    scanf("%19s", newPass);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == sid) {
            strcpy(s.password, newPass);
            fseek(fp, -sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            break;
        }
    }

    fclose(fp);

    printf(found ? "Password updated.\n" : "Student ID not found.\n");
    pauseScreen();
}

// ------------------- MENUS --------------------

void managementMenu() {
    int c;
    while (1) {
        printf("\n----- MANAGEMENT MENU -----\n");
        printf("1. Add Student\n2. View All Students\n3. Update Student\n4. Delete Student\n5. Change Student ID\n6. View Tickets\n7. Close Ticket\n0. Logout\n");
        printf("Choose: ");
        scanf("%d", &c);

        switch (c) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: changeStudentId(); break;
            case 6: viewTickets(); break;
            case 7: closeTicket(); break;
            case 0: return;
            default: printf("Invalid.\n"); pauseScreen();
        }
    }
}

void studentMenu(int sid) {
    int c;
    while (1) {
        printf("\n----- STUDENT MENU -----\n");
        printf("1. View My Details\n2. Raise Ticket\n3. Change Password\n0. Logout\n");
        printf("Choose: ");
        scanf("%d", &c);

        switch (c) {
            case 1: viewMyDetails(sid); break;
            case 2: raiseTicket(sid); break;
            case 3: changePassword(sid); break;
            case 0: return;
            default: printf("Invalid.\n"); pauseScreen();
        }
    }
}

// ------------------- MAIN --------------------

int main() {
    int ch, sid;

    while (1) {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Management Login\n2. Student Login\n0. Exit\n");
        printf("Choose: ");
        scanf("%d", &ch);

        if (ch == 1) {
            if (managementLogin()) managementMenu();
            else { printf("Login failed.\n"); pauseScreen(); }
        }
        else if (ch == 2) {
            if (studentLogin(&sid)) studentMenu(sid);
            else { printf("Login failed.\n"); pauseScreen(); }
        }
        else if (ch == 0) {
            printf("\nExiting...\n");
            return 0;
        }
        else {
            printf("Invalid.\n");
            pauseScreen();
        }
    }

    return 0;
}
