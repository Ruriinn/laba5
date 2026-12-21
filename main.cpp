#include <stdio.h>
#include <stdlib.h>

struct MatrixData{
    int k;
    int *board;
    double count;
} ;

int AvailableMatrix(struct MatrixData *d, int row, int col) {
    for (int r = 0; r < row; r++) {
        for (int c = 0; c < d->k; c++) {
            if (d->board[r * d->k + c] == 1) {
                if (c == col || abs(r - row) == abs(c - col)) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

void PrintMatrix(struct MatrixData *d) {
    for (int i = 0; i < d->k; i++) {
        for (int j = 0; j < d->k; j++) {
            printf("%d ", d->board[i * d->k + j]);
        }
        printf("\n");
    }
    printf("\n");
}

void SolvesMatrix(struct MatrixData *d, int row) {
    if (row == d->k) {
        d->count++;
        printf("Solution %f:\n", d->count);
        PrintMatrix(d);
        return;
    }

    for (int col = 0; col < d->k; col++) {
        if (AvailableMatrix(d, row, col)) {
            d->board[row * d->k + col] = 1;
            SolvesMatrix(d, row + 1);

            d->board[row * d->k + col] = 0;
        }
    }
}

double AlgoMatrix(int k) {

    struct MatrixData d;

    d.k = k;
    d.count = 0;
    d.board = (int*)calloc((size_t)k * k, sizeof(int));

    if (d.board == NULL) {
        printf("Memory error\n");
        return 0;
    }

    SolvesMatrix(&d, 0);

    return d.count;
}

struct LectureData{
    int k;

    int *S;  // Занятые столбцы
    int *R;  // Диагонали j - i
    int *L;  // Диагонали j + i
    int *Q;  // Положение ферзей

    double count;
} ;

void PrintLecture(struct LectureData *d) {

    for (int i = 0; i < d->k; i++) {
        for (int j = 0; j < d->k; j++) {
            if (d->Q[i] == j)
                printf("1 ");
            else
                printf("0 ");
        }
        printf("\n");
    }

    printf("\n");
}

void Queen(struct LectureData *d, int j) {

    for (int i = 0; i < d->k; i++) {

        int r = j - i + d->k - 1;
        int l = j + i;

        if (d->S[i] == 0 && d->R[r] == 0 && d->L[l] == 0) {
            d->S[i] = 1;
            d->R[r] = 1;
            d->L[l] = 1;
            d->Q[j] = i;

            if (j == d->k - 1) {
                d->count++;
                printf("Solutin %f:\n", d->count);
                PrintLecture(d);

            } else {
                Queen(d, j + 1);
            }

            d->S[i] = 0;
            d->R[r] = 0;
            d->L[l] = 0;
        }
    }
}

double AlgoLecture(int k) {

    struct LectureData d;

    d.k = k;
    d.count = 0;

    d.S = (int*)calloc(k, sizeof(int));
    d.R = (int*)calloc(2 * k - 1, sizeof(int));
    d.L = (int*)calloc(2 * k - 1, sizeof(int));
    d.Q = (int*)malloc(k * sizeof(int));

    if (!d.S || !d.R || !d.L || !d.Q) {
        printf("Memory error\n");
        return 0;
    }

    Queen(&d, 0);

    double result = d.count;

    return result;
}

int main() {

    int k;

    printf("Input k: ");


    if (scanf("%d", &k)!=1 || k <= 0) {
        printf("Input error\n");
        return 0;
    }

    double count1 = AlgoMatrix(k);
    printf("Solutions number: %f\n", count1);
    double count2 = AlgoLecture(k);
    printf("Solutions number: %f\n", count2);

    return 0;
}
