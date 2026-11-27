
#include <stdio.h>
#include <string.h>

#define SUBJECTS 5
#define MAX 50

struct Student {
    int roll;
    char name[50];
    float marks[SUBJECTS];
    float total;
    float percentage;
    char grade;
    int pass;
};

void calculate(struct Student *s) {
    s->total = 0;
    s->pass = 1;

    for (int i = 0; i < SUBJECTS; i++) {
        s->total += s->marks[i];

        if (s->marks[i] < 35) {
            s->pass = 0;
        }
    }

    s->percentage = s->total / SUBJECTS;

    if (!s->pass)
        s->grade = 'F';
    else if (s->percentage >= 90)
        s->grade = 'A';
    else if (s->percentage >= 80)
        s->grade = 'B';
    else if (s->percentage >= 70)
        s->grade = 'C';
    else if (s->percentage >= 60)
        s->grade = 'D';
    else
        s->grade = 'E';
}

void display(struct Student s) {
    printf("\n===== STUDENT REPORT =====\n");
    printf("Roll Number : %d\n", s.roll);
    printf("Name        : %s\n", s.name);

    printf("\nSubject Marks:\n");

    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d : %.2f\n",
               i + 1, s.marks[i]);
    }

    printf("\nTotal      : %.2f/500\n", s.total);
    printf("Percentage : %.2f%%\n", s.percentage);
    printf("Grade      : %c\n", s.grade);
    printf("Result     : %s\n",
           s.pass ? "PASS" : "FAIL");

    printf("==========================\n");
}

int main() {
    struct Student students[MAX];
    int count = 0, choice, roll, found;

    do {
        printf("\n===== STUDENT MARKS CALCULATOR =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            if (count >= MAX) {
                printf("Student limit reached!\n");
                break;
            }

            printf("Enter Roll Number: ");
            scanf("%d", &students[count].roll);

            found = 0;
            for (int i = 0; i < count; i++) {
                if (students[i].roll == students[count].roll)
                    found = 1;
            }

            if (found) {
                printf("Roll number already exists!\n");
                break;
            }

            printf("Enter Student Name: ");
            scanf(" %49[^\n]", students[count].name);

            for (int i = 0; i < SUBJECTS; i++) {
                do {
                    printf("Enter Subject %d Marks (0-100): ", i + 1);
                    scanf("%f", &students[count].marks[i]);

                    if (students[count].marks[i] < 0 ||
                        students[count].marks[i] > 100)
                        printf("Invalid marks! Try again.\n");

                } while (students[count].marks[i] < 0 ||
                         students[count].marks[i] > 100);
            }

            calculate(&students[count]);
            display(students[count]);
            count++;
            break;

        case 2:
            if (count == 0) {
                printf("No student records available.\n");
            } else {
                for (int i = 0; i < count; i++) {
                    display(students[i]);
                }
            }
            break;

        case 3:
            printf("Enter Roll Number to Search: ");
            scanf("%d", &roll);

            found = 0;

            for (int i = 0; i < count; i++) {
                if (students[i].roll == roll) {
                    display(students[i]);
                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Student not found!\n");

            break;

        case 4:
            printf("Thank you for using the program!\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
