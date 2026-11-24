// Feature: dynamic memory (malloc, calloc, realloc, free).
// Typical use: allocate an array, fill it, use it through a pointer, grow it, release it.
#include <stdio.h>
#include <stdlib.h>

int *make_squares(int n) {
    int *p = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i = i + 1) p[i] = i * i;
    return p;                                          // memory outlives the function
}

int sum(int *p, int n) {
    int s = 0;
    for (int i = 0; i < n; i = i + 1) s = s + p[i];
    return s;
}

int main(void) {
    printf("[malloc]\n");
    int *a = make_squares(6);
    printf("%d %d %d sum=%d\n", a[0], a[3], a[5], sum(a, 6));

    printf("[calloc gives zeroed memory]\n");
    int *z = (int *)calloc(5, sizeof(int));
    printf("%d %d %d\n", z[0], z[2], z[4]);
    z[2] = 9;
    printf("%d\n", sum(z, 5));

    printf("[realloc keeps the old contents]\n");
    a = (int *)realloc(a, 10 * sizeof(int));
    for (int i = 6; i < 10; i = i + 1) a[i] = i * i;
    printf("%d %d %d sum=%d\n", a[0], a[5], a[9], sum(a, 10));

    printf("[char buffer]\n");
    char *s = (char *)malloc(6);
    s[0] = 'h'; s[1] = 'i'; s[2] = 0;
    printf("%s\n", s);

    printf("[free]\n");
    free(a);
    free(z);
    free(s);
    printf("freed\n");
    return 0;
}
