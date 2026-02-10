#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct stud {
    int roll_no;
};

void accept(struct stud s1[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("\nEnter details for student %d:\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &s1[i].roll_no);
    }
}

void display(struct stud s1[], int n) {
    int i;
    printf("\nRoll Nos:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", s1[i].roll_no);
    }
    printf("\n");
}

void printaftersorting(struct stud s1[], int n) {
    printf("\nAfter Sorting:\n");
    display(s1, n);
}

void bubble_sort(struct stud s1[], int n) {
    int i, j;
    struct stud temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (s1[j].roll_no > s1[j + 1].roll_no) {
                temp = s1[j];
                s1[j] = s1[j + 1];
                s1[j + 1] = temp;
            }
        }
    }
}

void insertion_sort(struct stud s1[], int n) {
    int i, j;
    struct stud key;
    for (i = 1; i < n; i++) {
        key = s1[i];

        
        j = i - 1;
        while (j >= 0 && s1[j].roll_no > key.roll_no) {
            s1[j + 1] = s1[j];
            j--;
        }
        s1[j + 1] = key;
    }
}

void selection_sort(struct stud s1[], int n) {
    int i, j, min;
    struct stud temp;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (s1[j].roll_no < s1[min].roll_no) {
                min = j;
            }
        }
        if (min != i) {
            temp = s1[i];
            s1[i] = s1[min];
            s1[min] = temp;
        }
    }
}

int main() {
    struct stud s1[60];
    int n, ch;

    printf("Enter number of students: ");
    scanf("%d", &n);

    accept(s1, n);
    printf("\nBefore Sorting:\n");
    display(s1, n);

    while (1) {
        printf("\n1. Bubble Sort");
        printf("\n2. Insertion Sort");
        printf("\n3. Selection Sort");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            bubble_sort(s1, n);
            printaftersorting(s1, n);
            break;
        case 2:
            insertion_sort(s1, n);
            printaftersorting(s1, n);
            break;
        case 3:
            selection_sort(s1, n);
            printaftersorting(s1, n);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

}
