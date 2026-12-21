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

int main() {

    int k;

    printf("Input k: ");


    if (scanf("%d", &k)!=1 || k <= 0) {
        printf("Input error\n");
        return 0;
    }

    double count1 = AlgoMatrix(k);
    printf("Solutions number: %f\n", count1);

    return 0;
}
