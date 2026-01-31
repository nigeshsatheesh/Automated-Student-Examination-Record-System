#include <stdio.h>
#include <string.h>

#define MAX 50
#define SUBJECTS 5

// Structure definition
struct Student {
    int roll;
    char name[50];
    char branch[30];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade;
};

struct Student s[MAX];
int count = 0;

// Function declarations
void addStudent();
void enterMarks();
void calculateResult(int i);
void displayByRoll();
void displayAllSorted();
void searchByName();
void saveToFile();
void loadFromFile();
int isRollExists(int roll);
void menu();

// Main function
int main() {
    loadFromFile();
    menu();
    return 0;
}

// Menu function
void menu() {
    int choice;
    do {
        printf("\n===== STUDENT EXAMINATION SYSTEM =====");
        printf("\n1. Add Student");
        printf("\n2. Enter Marks");
        printf("\n3. Display Result by Roll No");
        printf("\n4. Display All Students (Sorted by Percentage)");
        printf("\n5. Search Student by Name");
        printf("\n6. Save Records");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: enterMarks(); break;
            case 3: displayByRoll(); break;
            case 4: displayAllSorted(); break;
            case 5: searchByName(); break;
            case 6: saveToFile(); break;
            case 0: saveToFile(); printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

// Add student
void addStudent() {
    if (count >= MAX) {
        printf("Student limit reached!\n");
        return;
    }

    int roll;
    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    if (isRollExists(roll)) {
        printf("Roll number already exists!\n");
        return;
    }

    s[count].roll = roll;
    printf("Enter Name: ");
    scanf(" %[^\n]", s[count].name);
    printf("Enter Branch: ");
    scanf(" %[^\n]", s[count].branch);

    s[count].total = 0;
    s[count].percentage = 0;
    s[count].grade = '-';

    count++;
    printf("Student added successfully!\n");
}

// Enter marks
void enterMarks() {
    int roll, found = -1;
    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int j = 0; j < SUBJECTS; j++) {
        do {
            printf("Enter marks for subject %d (0-100): ", j + 1);
            scanf("%d", &s[found].marks[j]);
        } while (s[found].marks[j] < 0 || s[found].marks[j] > 100);
    }

    calculateResult(found);
    printf("Marks entered and result calculated!\n");
}

// Calculate result
void calculateResult(int i) {
    s[i].total = 0;
    for (int j = 0; j < SUBJECTS; j++)
        s[i].total += s[i].marks[j];

    s[i].percentage = s[i].total / (float)SUBJECTS;

    if (s[i].percentage >= 90) s[i].grade = 'A';
    else if (s[i].percentage >= 75) s[i].grade = 'B';
    else if (s[i].percentage >= 60) s[i].grade = 'C';
    else if (s[i].percentage >= 40) s[i].grade = 'D';
    else s[i].grade = 'F';
}

// Display by roll number
void displayByRoll() {
    int roll;
    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            printf("\nRoll: %d\nName: %s\nBranch: %s", s[i].roll, s[i].name, s[i].branch);
            printf("\nTotal: %d\nPercentage: %.2f\nGrade: %c\n",
                   s[i].total, s[i].percentage, s[i].grade);
            return;
        }
    }
    printf("Student not found!\n");
}

// Display all sorted by percentage
void displayAllSorted() {
    struct Student temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].percentage < s[j].percentage) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\nRoll\tName\t\tPercentage\tGrade\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%-15s\t%.2f\t\t%c\n",
               s[i].roll, s[i].name, s[i].percentage, s[i].grade);
    }
}

// Search by name (partial match)
void searchByName() {
    char key[50];
    printf("Enter name to search: ");
    scanf(" %[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strstr(s[i].name, key)) {
            printf("Found: Roll %d | Name %s | %.2f%%\n",
                   s[i].roll, s[i].name, s[i].percentage);
        }
    }
}

// Save to file
void saveToFile() {
    FILE *fp = fopen("students.dat", "wb");
    if (!fp) return;
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);
}

// Load from file
void loadFromFile() {
    FILE *fp = fopen("students.dat", "rb");
    if (!fp) return;
    fread(&count, sizeof(int), 1, fp);
    fread(s, sizeof(struct Student), count, fp);
    fclose(fp);
}

// Check roll number uniqueness
int isRollExists(int roll) {
    for (int i = 0; i < count; i++)
        if (s[i].roll == roll)
            return 1;
    return 0;
}