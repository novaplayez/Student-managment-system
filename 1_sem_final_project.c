#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure to store student details
struct Student {
    int roll;
    char name[50];
    char branch[10];
    float marks;
};

// Function prototypes
void addRecord();
void displayAll();
void searchRecord();
void updateRecord();
void deleteRecord();

int main() {
    int choice;

    // Infinite loop to keep the menu running until the user chooses to exit
    while (1) {
        printf("\n--- Student Management System ---");
        printf("\n1. Add Student Record");
        printf("\n2. Display All Records");
        printf("\n3. Search Student by Roll No");
        printf("\n4. Update Student Record");
        printf("\n5. Delete Student Record");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayAll(); break;
            case 3: searchRecord(); break;
            case 4: updateRecord(); break;
            case 5: deleteRecord(); break;
            case 6: exit(0);
            default: printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to add a new student record to the file
void addRecord() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    getchar(); 
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; 

    printf("Enter Branch: ");
    scanf("%s", s.branch);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("\nRecord added successfully!\n");
}

// Function to read and display all records
void displayAll() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "rb");
    if (fp == NULL) {
        printf("\nNo records found or file error.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s", "Roll No", "Name", "Branch", "Marks");
    printf("\n----------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-20s %-10s %-10.2f\n", s.roll, s.name, s.branch, s.marks);
    }

    fclose(fp);
}

// Function to search by roll number
void searchRecord() {
    FILE *fp;
    struct Student s;
    int targetRoll, found = 0;

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &targetRoll);

    fp = fopen("student.dat", "rb");
    if (fp == NULL) return;

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == targetRoll) {
            printf("\nRecord Found:\nName: %s\nBranch: %s\nMarks: %.2f\n", s.name, s.branch, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) printf("\nRecord not found!\n");
    fclose(fp);
}

// Function to update a record
void updateRecord() {
    FILE *fp;
    struct Student s;
    int targetRoll, found = 0;

    printf("\nEnter Roll Number to update: ");
    scanf("%d", &targetRoll);

    fp = fopen("student.dat", "rb+");
    if (fp == NULL) return;

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == targetRoll) {
            printf("\nEnter New Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("Enter New Branch: ");
            scanf("%s", s.branch);
            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, fp);
            found = 1;
            printf("\nRecord updated successfully!\n");
            break;
        }
    }
    if (!found) printf("\nRecord not found!\n");
    fclose(fp);
}

// Function to delete a record
void deleteRecord() {
    FILE *fp, *ft;
    struct Student s;
    int targetRoll, found = 0;

    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &targetRoll);

    fp = fopen("student.dat", "rb");
    ft = fopen("temp.dat", "wb");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == targetRoll) found = 1;
        else fwrite(&s, sizeof(struct Student), 1, ft);
    }

    fclose(fp);
    fclose(ft);
    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found) printf("\nRecord deleted successfully!\n");
    else printf("\nRecord not found!\n");
}