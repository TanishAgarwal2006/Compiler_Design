// Feature: dynamic memory, second program: data structures built on malloc, calloc and realloc.
// Typical use: a heap array that is sorted, a calloc'd matrix used as a flat array, a growing stack
// kept with realloc, and a linked list stored as indexes in two heap arrays.
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("[a heap array, sorted by insertion]\n");
    int n = 8;
    int *a = (int *)malloc(n * sizeof(int));
    int seed = 7;
    for (int i = 0; i < n; i = i + 1) { seed = (seed * 5 + 3) % 31; a[i] = seed; }
    for (int i = 1; i < n; i = i + 1) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j = j - 1; }
        a[j + 1] = key;
    }
    for (int i = 0; i < n; i = i + 1) printf("%d ", a[i]);
    printf("\n");
    free(a);

    printf("[calloc: a 3 x 4 matrix as a flat array, starts at zero]\n");
    int rows = 3, cols = 4;
    int *m = (int *)calloc(rows * cols, sizeof(int));
    int zero = 0;
    for (int i = 0; i < rows * cols; i = i + 1) zero = zero + m[i];
    for (int r = 0; r < rows; r = r + 1)
        for (int c = 0; c < cols; c = c + 1) m[r * cols + c] = r * 10 + c;
    printf("zero=%d m[2][3]=%d m[1][0]=%d\n", zero, m[2 * cols + 3], m[1 * cols + 0]);
    free(m);

    printf("[a stack that grows with realloc]\n");
    int cap = 2, top = 0;
    int *stack = (int *)malloc(cap * sizeof(int));
    for (int v = 1; v <= 9; v = v + 1) {
        if (top == cap) { cap = cap * 2; stack = (int *)realloc(stack, cap * sizeof(int)); }
        stack[top] = v * v;
        top = top + 1;
    }
    printf("cap=%d top=%d\n", cap, top);
    while (top > 0) { top = top - 1; printf("%d ", stack[top]); }
    printf("\n");
    free(stack);

    printf("[a linked list stored as indexes in two heap arrays]\n");
    int *value = (int *)malloc(5 * sizeof(int));
    int *next = (int *)malloc(5 * sizeof(int));
    value[0] = 10; next[0] = 3;
    value[1] = 40; next[1] = -1;
    value[2] = 30; next[2] = 1;
    value[3] = 20; next[3] = 2;
    int at = 0, total = 0;
    while (at != -1) { printf("%d ", value[at]); total = total + value[at]; at = next[at]; }
    printf("\ntotal=%d\n", total);
    free(value);
    free(next);
    return 0;
}
