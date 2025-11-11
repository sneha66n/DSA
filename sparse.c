#include <stdio.h>
#define MAX 100

void accept(int matrix[10][10], int a, int b) {
    int i, j;
    printf("Enter elements of the matrix (%d x %d):\n", a, b);
    for (i = 0; i < a; i++) {
        for (j = 0; j < b; j++) {
            printf("Element %d %d: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

int compact(int matrix[10][10], int a, int b, int c[MAX][3]) {
    int i, j, k = 1;
    for (i = 0; i < a; i++) {
        for (j = 0; j < b; j++) {
            if (matrix[i][j] != 0) {
                c[k][0] = i;
                c[k][1] = j;
                c[k][2] = matrix[i][j];
                k++;
            }
        }
    }
    c[0][0] = a;
    c[0][1] = b;
    c[0][2] = k - 1;
    return k;
}

void displayCompact(int c[MAX][3], int size) {
    int i;
    printf("\nRow Col Value\n");
    for (i = 0; i < size; i++) {
        printf("%d   %d   %d\n", c[i][0], c[i][1], c[i][2]);
    }
}

void transpose(int aMat[MAX][3], int bMat[MAX][3]) {
    int m = aMat[0][0];
    int n = aMat[0][1];
    int t = aMat[0][2];
    int i, col, q = 1;

    bMat[0][0] = n;
    bMat[0][1] = m;
    bMat[0][2] = t;

    if (t <= 0) return;

    for (col = 0; col < n; col++) {
        for (i = 1; i <= t; i++) {
            if (aMat[i][1] == col) {
                bMat[q][0] = aMat[i][1];
                bMat[q][1] = aMat[i][0];
                bMat[q][2] = aMat[i][2];
                q++;
            }
        }
    }
}

void fasttranspose(int aMat[MAX][3], int bMat[MAX][3]) {
    int row_terms[MAX] = {0}, start_pos[MAX];
    int i, j, num_cols, num_nonzero, q;

    num_cols = aMat[0][1];
    num_nonzero = aMat[0][2];

    bMat[0][0] = aMat[0][1];
    bMat[0][1] = aMat[0][0];
    bMat[0][2] = aMat[0][2];

    if (num_nonzero <= 0) return;

    for (i = 1; i <= num_nonzero; i++)
        row_terms[aMat[i][1]]++;

    start_pos[0] = 1;
    for (i = 1; i < num_cols; i++)
        start_pos[i] = start_pos[i - 1] + row_terms[i - 1];

    for (i = 1; i <= num_nonzero; i++) {
        j = start_pos[aMat[i][1]]++;
        bMat[j][0] = aMat[i][1];
        bMat[j][1] = aMat[i][0];
        bMat[j][2] = aMat[i][2];
    }
}

int main() {
    int matrix[10][10];
    int b[MAX][3], transposedMatrix[MAX][3];
    int a, bCol, size = 0;
    int choice;

    printf("Enter number of rows: ");
    scanf("%d", &a);
    printf("Enter number of columns: ");
    scanf("%d", &bCol);

    accept(matrix, a, bCol);

    printf("\nMenu:\n");
    printf("1. Compact \n");
    printf("2. Transpose \n");
    printf("3. Fast Transpose \n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            size = compact(matrix, a, bCol, b);
            displayCompact(b, size);
            break;

        case 2:
            size = compact(matrix, a, bCol, b);
            transpose(b, transposedMatrix);
            displayCompact(transposedMatrix, transposedMatrix[0][2] + 1);
            break;

        case 3:
            size = compact(matrix, a, bCol, b);
            fasttranspose(b, transposedMatrix);
            displayCompact(transposedMatrix, transposedMatrix[0][2] + 1);
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}