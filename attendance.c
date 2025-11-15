#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    int totalClasses;
    int present;
};
void addStudent();
void markAttendance();
void viewReport();

int main() {
    int choice;

    while (1) {
        printf("\n===== Attendance Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Mark Attendance\n");
        printf("3. View Attendance Report\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                markAttendance();
                break;
            case 3:
                viewReport();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
void addStudent() {
    FILE *fp = fopen("attendance.txt", "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;

    printf("Enter Roll: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf("%s", s.name);

    s.totalClasses = 0;
    s.present = 0;

    fprintf(fp, "%d %s %d %d\n", s.roll, s.name, s.totalClasses, s.present);

    fclose(fp);

    printf("Student added successfully!\n");
}
void markAttendance() {
    FILE *fp = fopen("attendance.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }
    struct Student s;
    int roll, found = 0;

    printf("Enter Roll to mark attendance: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %d %d", &s.roll, s.name, &s.totalClasses, &s.present) == 4) {
        if (s.roll == roll) {
            found = 1;
            s.totalClasses++;
            char status;
            printf("Present? (y/n): ");
            scanf(" %c", &status);
            if (status == 'y' || status == 'Y') {
                s.present++;
            }

            printf("Attendance updated!\n");
        }

        fprintf(temp, "%d %s %d %d\n", s.roll, s.name, s.totalClasses, s.present);
    }

    fclose(fp);
    fclose(temp);
    if (!found) {
        printf("Student not found!\n");
    }
    remove("attendance.txt");
    rename("temp.txt", "attendance.txt");
}

void viewReport() {
    FILE *fp = fopen("attendance.txt", "r");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    struct Student s;
    printf("\n===== Attendance Report =====\n");
    printf("Roll\tName\tPresent/Total\tPercentage\n");
    printf("---------------------------------------------\n");

    while (fscanf(fp, "%d %s %d %d", &s.roll, s.name, &s.totalClasses, &s.present) == 4) {
        float percentage = 0;

        if (s.totalClasses > 0)
            percentage = (s.present * 100.0) / s.totalClasses;

        printf("%d\t%s\t%d/%d\t\t%.2f%%\n",
               s.roll, s.name, s.present, s.totalClasses, percentage);
    }

    fclose(fp);
}
