// Feature: multi-dimensional arrays.
// Typical use: 2-D and 3-D arrays, nested initialisers, nested loops, passing arrays and rows to functions.
#include <stdio.h>

int trace(int m[3][3]) {
    int t = 0;
    for (int i = 0; i < 3; i = i + 1) t = t + m[i][i];
    return t;
}

int row_sum(int row[], int n) {                      // one row of a 2-D array passed as 1-D array
    int s = 0;
    for (int i = 0; i < n; i = i + 1) s = s + row[i];
    return s;
}

int main(void) {
    printf("[2-D with nested initialiser]\n");
    int m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    printf("%d %d %d\n", m[0][0], m[1][2], m[2][1]);
    printf("trace=%d\n", trace(m));

    printf("[loops]\n");
    int t[3][3];
    for (int i = 0; i < 3; i = i + 1)
        for (int j = 0; j < 3; j = j + 1) t[j][i] = m[i][j];       // transpose
    for (int i = 0; i < 3; i = i + 1) printf("%d %d %d\n", t[i][0], t[i][1], t[i][2]);

    printf("[rows as arguments]\n");
    printf("%d %d %d\n", row_sum(m[0], 3), row_sum(m[1], 3), row_sum(m[2], 3));

    printf("[partial initialiser and flat initialiser]\n");
    int p[2][3] = {{1}, {4, 5}};
    int q[2][3] = {1, 2, 3, 4, 5, 6};                // flat list fills row by row
    printf("%d %d %d | %d %d %d\n", p[0][0], p[0][1], p[1][1], q[0][2], q[1][0], q[1][2]);

    printf("[3-D array]\n");
    int cube[2][2][2];
    int n = 0;
    for (int i = 0; i < 2; i = i + 1)
        for (int j = 0; j < 2; j = j + 1)
            for (int k = 0; k < 2; k = k + 1) { cube[i][j][k] = n; n = n + 1; }
    printf("%d %d %d\n", cube[0][0][1], cube[1][0][0], cube[1][1][1]);

    printf("[char grid]\n");
    char g[2][3] = {{'a', 'b', 'c'}, {'x', 'y', 'z'}};
    printf("%c%c%c %c%c%c\n", g[0][0], g[0][1], g[0][2], g[1][0], g[1][1], g[1][2]);
    return 0;
}
