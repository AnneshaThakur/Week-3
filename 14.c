#include <stdio.h>

#define MAX 10

void readMatrix(int p, int q, int r, int A[MAX][MAX][MAX]) {
    printf("Enter elements of the matrix (%d x %d x %d):\n", p, q, r);
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < r; k++) {
                scanf("%d", &A[i][j][k]);
            }
        }
    }
}

void displayMatrix(int p, int q, int r, int A[MAX][MAX][MAX]) {
    printf("Matrix (%d x %d x %d):\n", p, q, r);
    for (int i = 0; i < p; i++) {
        printf("Layer %d:\n", i + 1);
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < r; k++) {
                printf("%d ", A[i][j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

void sumMatrix(int p, int q, int r, int A[MAX][MAX][MAX], int B[MAX][MAX][MAX], int C[MAX][MAX][MAX]) {
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < r; k++) {
                C[i][j][k] = A[i][j][k] + B[i][j][k];
            }
        }
    }
    printf("Sum of the matrices:\n");
    displayMatrix(p, q, r, C);
}

void transposeMatrix(int p, int q, int r, int A[MAX][MAX][MAX]) {
    int T[MAX][MAX][MAX];
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < r; k++) {
                T[j][i][k] = A[i][j][k];  // transpose along first 2 dimensions
            }
        }
    }
    printf("Transpose of the matrix (across p & q):\n");
    displayMatrix(q, p, r, T);
}

void productMatrix(int p, int q, int r, int A[MAX][MAX][MAX], int B[MAX][MAX][MAX]) {
    int C[MAX][MAX][MAX] = {0};
    // Matrix multiplication on each layer (p × q × r treated as p layers of q×r)
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < r; k++) {
                for (int l = 0; l < r; l++) {
                    C[i][j][k] += A[i][j][l] * B[i][l][k];
                }
            }
        }
    }
    printf("Product of the matrices:\n");
    displayMatrix(p, q, r, C);
}

int main() {
    int p, q, r, choice;
    int A[MAX][MAX][MAX], B[MAX][MAX][MAX], C[MAX][MAX][MAX];

    printf("Enter dimensions p, q, r: ");
    scanf("%d %d %d", &p, &q, &r);

    printf("\nEnter first matrix:\n");
    readMatrix(p, q, r, A);
    printf("\nEnter second matrix:\n");
    readMatrix(p, q, r, B);

    do {
        printf("\n---- MENU ----\n");
        printf("1. Display Matrices\n");
        printf("2. Sum of Matrices\n");
        printf("3. Transpose of First Matrix\n");
        printf("4. Product of Matrices\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFirst Matrix:\n");
                displayMatrix(p, q, r, A);
                printf("Second Matrix:\n");
                displayMatrix(p, q, r, B);
                break;
            case 2:
                sumMatrix(p, q, r, A, B, C);
                break;
            case 3:
                transposeMatrix(p, q, r, A);
                break;
            case 4:
                productMatrix(p, q, r, A, B);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
