#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining the Student Structure
struct Student {
    int id;
    char name[50];
    float marks;
};

int main() {
    struct Student s;
    int choice, searchId, found;
    FILE *fp, *tempFp;

    while (1) {
        printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by ID\n");
        printf("4. Delete Record by ID\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 5) {
            printf("Exiting program. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: // ADD RECORD (Appending to File)
                fp = fopen("students.txt", "a");
                if (fp == NULL) {
                    printf("Error opening file!\n");
                    break;
                }
                printf("\nEnter Student ID: ");
                scanf("%d", &s.id);
                printf("Enter Student Name: ");
                scanf("%s", s.name);
                printf("Enter Student Marks: ");
                scanf("%f", &s.marks);

                // Writing struct data into the file text line
                fprintf(fp, "%d %s %.2f\n", s.id, s.name, s.marks);
                fclose(fp);
                printf("Student record saved successfully to file!\n");
                break;

            case 2: // DISPLAY ALL RECORDS (Reading from File)
                fp = fopen("students.txt", "r");
                if (fp == NULL) {
                    printf("\nNo records found! (students.txt does not exist yet).\n");
                    break;
                }
                printf("\n--- Stored Student Records ---\n");
                found = 0;
                // Reading line-by-line into the struct attributes until End-Of-File (EOF)
                while (fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF) {
                    printf("ID: %d | Name: %s | Marks: %.2f\n", s.id, s.name, s.marks);
                    found = 1;
                }
                if (!found) {
                    printf("The record file is empty.\n");
                }
                fclose(fp);
                break;

            case 3: // SEARCH RECORD BY ID
                fp = fopen("students.txt", "r");
                if (fp == NULL) {
                    printf("\nNo records available to search.\n");
                    break;
                }
                printf("\nEnter Student ID to search: ");
                scanf("%d", &searchId);
                found = 0;

                while (fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF) {
                    if (s.id == searchId) {
                        printf("\nRecord Found! ID: %d | Name: %s | Marks: %.2f\n", s.id, s.name, s.marks);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Student with ID %d not found.\n", searchId);
                }
                fclose(fp);
                break;

            case 4: // DELETE RECORD BY ID (Filtering to a temporary file)
                fp = fopen("students.txt", "r");
                if (fp == NULL) {
                    printf("\nNo records available to delete.\n");
                    break;
                }
                printf("\nEnter Student ID to delete: ");
                scanf("%d", &searchId);

                tempFp = fopen("temp.txt", "w");
                found = 0;

                while (fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF) {
                    if (s.id == searchId) {
                        found = 1; // Skip writing this line to target delete
                    } else {
                        fprintf(tempFp, "%d %s %.2f\n", s.id, s.name, s.marks);
                    }
                }
                fclose(fp);
                fclose(tempFp);

                // Replacing old file with updated temp file
                remove("students.txt");
                rename("temp.txt", "students.txt");

                if (found) {
                    printf("Student record deleted successfully!\n");
                } else {
                    printf("Record with ID %d not found.\n", searchId);
                }
                break;

            default:
                printf("Invalid choice! Please select an option between 1 and 5.\n");
        }
    }
    return 0;
}