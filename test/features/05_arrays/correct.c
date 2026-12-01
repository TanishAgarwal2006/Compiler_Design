// Feature: one-dimensional arrays (int, char, float).
// Typical use: declaration, initialiser lists, indexing, loops over elements, arrays as arguments.
#include <stdio.h>

int sum(int v[], int n) {
    int s = 0;
    for (int i = 0; i < n; i = i + 1) s = s + v[i];
    return s;
}

void fill_squares(int v[], int n) {                  // an array argument is passed by reference
    for (int i = 0; i < n; i = i + 1) v[i] = i * i;
}

int max_of(int v[], int n) {
    int m = v[0];
    for (int i = 1; i < n; i = i + 1) if (v[i] > m) m = v[i];
    return m;
}

int main(void) {
    printf("[initialiser lists]\n");
    int a[5] = {4, 8, 15, 16, 23};
    int part[5] = {1, 2};                            // missing elements are 0
    int zeros[4] = {0};
    printf("%d %d %d\n", a[0], a[2], a[4]);
    printf("%d %d %d %d %d\n", part[0], part[1], part[2], part[3], part[4]);
    printf("%d %d\n", zeros[0], zeros[3]);

    printf("[element access and assignment]\n");
    a[1] = a[0] + a[3];
    a[4] = a[4] * 2;
    int i = 2;
    a[i + 1] = a[i] + 1;
    a[a[0] - 3] = 99;                                // index is an expression
    printf("%d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4]);

    printf("[loops and functions]\n");
    int sq[6];
    fill_squares(sq, 6);
    printf("sum=%d max=%d\n", sum(sq, 6), max_of(sq, 6));
    int rev[6];
    for (int k = 0; k < 6; k = k + 1) rev[k] = sq[5 - k];
    printf("%d %d %d\n", rev[0], rev[2], rev[5]);

    printf("[char and float arrays]\n");
    char word[4] = {'c', 'a', 't', 0};
    char up[4];
    for (int k = 0; k < 4; k = k + 1) up[k] = word[k] ? word[k] - 32 : 0;
    printf("%s %s\n", word, up);
    float w[3] = {0.5f, 1.25f, 2.0f};
    float total = 0;
    for (int k = 0; k < 3; k = k + 1) total = total + w[k];
    printf("%f\n", total);
    return 0;
}
