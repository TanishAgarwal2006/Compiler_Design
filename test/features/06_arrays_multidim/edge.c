// Feature: multi-dimensional arrays, edge cases.
// Row-major layout, 1xN and Nx1 arrays, global 2-D array, writing through a row argument,
// first dimension omitted in a parameter, sizeof of rows.
#include <stdio.h>

int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};

void set_row(int row[], int n, int v) {              // modifies the caller's row
    for (int i = 0; i < n; i = i + 1) row[i] = v;
}

int corner_sum(int m[][4], int rows) {               // first dimension left open
    return m[0][0] + m[0][3] + m[rows - 1][0] + m[rows - 1][3];
}

int main(void) {
    printf("[row-major layout: rows are contiguous]\n");
    int flat[6];
    for (int i = 0; i < 2; i = i + 1)
        for (int j = 0; j < 3; j = j + 1) flat[i * 3 + j] = grid[i][j] * 10;
    printf("%d %d %d\n", flat[0], flat[3], flat[5]);

    printf("[1xN and Nx1]\n");
    int wide[1][4] = {{1, 2, 3, 4}};
    int tall[4][1] = {{5}, {6}, {7}, {8}};
    printf("%d %d\n", wide[0][3], tall[3][0]);

    printf("[row passed to a function is changed in place]\n");
    int m[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    set_row(m[1], 4, 0);
    printf("%d %d %d %d\n", m[1][0], m[1][3], m[0][0], m[2][3]);
    printf("corners=%d\n", corner_sum(m, 3));

    printf("[global 2-D array and sizeof]\n");
    grid[1][2] = grid[0][0] + grid[0][2];
    printf("%d %d\n", grid[1][2], grid[1][1]);
    printf("%d %d %d\n", sizeof(grid), sizeof(grid[0]), sizeof(grid[0][0]));

    printf("[multi-dimensional zero fill]\n");
    int z[3][3] = {{0}};
    int total = 0;
    for (int i = 0; i < 3; i = i + 1) for (int j = 0; j < 3; j = j + 1) total = total + z[i][j];
    printf("%d\n", total);
    return 0;
}
