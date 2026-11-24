// Feature: one-dimensional arrays, edge cases.
// Size 1, first and last element, index from a char, array size from a constant expression,
// global arrays, static local array, whole array initialised by a loop, sizeof.
#include <stdio.h>

int table[4] = {10, 20, 30, 40};                    // global array with initialiser
int unset[3];                                       // global arrays start as 0
enum { N = 3 };

int counter(void) {
    static int hits[2];                             // static local array keeps its values
    hits[0] = hits[0] + 1;
    hits[1] = hits[1] + 10;
    return hits[0] + hits[1];
}

int main(void) {
    printf("[size 1 and first/last element]\n");
    int one[1] = {42};
    printf("%d\n", one[0]);
    int v[5] = {1, 2, 3, 4, 5};
    printf("%d %d\n", v[0], v[4]);

    printf("[index types and constant sizes]\n");
    char idx = 2;
    printf("%d\n", v[idx]);
    int by_enum[N * 2];                             // constant expression as size
    for (int i = 0; i < N * 2; i = i + 1) by_enum[i] = i;
    printf("%d %d\n", by_enum[N], by_enum[N * 2 - 1]);

    printf("%d\n", sizeof(v) / sizeof(v[0]));       // number of elements

    printf("[global and static arrays]\n");
    table[1] = table[0] + table[3];
    printf("%d %d %d\n", table[0], table[1], unset[2]);
    counter();
    counter();
    printf("%d\n", counter());

    printf("[array parameter modifies the caller's array]\n");
    int data[3] = {1, 2, 3};
    for (int i = 0; i < 3; i = i + 1) data[i] = data[i] * data[i];
    printf("%d %d %d\n", data[0], data[1], data[2]);

    printf("[negative values and chars]\n");
    int neg[3] = {-1, -2, -3};
    char text[6] = {'h', 'e', 'l', 'l', 'o', 0};
    printf("%d %d %s\n", neg[0] + neg[2], -neg[1], text);
    return 0;
}
