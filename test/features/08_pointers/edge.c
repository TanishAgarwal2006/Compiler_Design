// Feature: pointers, edge cases.
// One past the end, pointer comparison, char and float pointers (element size scaling),
// aliasing, three levels, pointer to a global, void* with casts, pointer to a row, array of pointers.
#include <stdio.h>
#include <stdlib.h>

int g = 5;

int main(void) {
    printf("[one past the end is allowed for comparison]\n");
    int a[3] = {1, 2, 3};
    int *p = a, *end = a + 3;
    int n = 0;
    while (p != end) { n = n + *p; p = p + 1; }
    printf("%d %d\n", n, p == end);
    printf("%d %d %d\n", a + 1 > a, a < end, (int)(end - a));

    printf("[arithmetic scales by the element size]\n");
    char s[4] = {'a', 'b', 'c', 'd'};
    char *cp = s + 3;
    float f[3] = {1.5f, 2.5f, 3.5f};
    float *fp = f + 2;
    printf("%c %d %f %d\n", *cp, (int)(cp - s), *fp, (int)(fp - f));
    printf("%f %f\n", *(f + 1), fp[-2]);

    printf("[aliasing]\n");
    int x = 1;
    int *p1 = &x, *p2 = &x;
    *p1 = 10;
    *p2 = *p2 + 1;
    printf("%d %d %d\n", x, *p1, *p2);

    printf("[pointer to a global and three levels]\n");
    int *pg = &g;
    *pg = *pg * 2;
    int **p2g = &pg;
    int ***p3g = &p2g;
    ***p3g = ***p3g + 1;
    printf("%d %d\n", g, ***p3g);

    printf("[array of pointers]\n");
    int u = 1, v = 2, w = 3;
    int *ptrs[3] = {&u, &v, &w};
    for (int i = 0; i < 3; i = i + 1) *ptrs[i] = *ptrs[i] * 10;
    printf("%d %d %d\n", u, v, w);

    printf("[void* and casts]\n");
    void *raw = malloc(8);
    int *ip = (int *)raw;
    ip[0] = 7; ip[1] = 8;
    printf("%d\n", ip[0] + ip[1]);
    free(raw);

    printf("[pointer to a row]\n");
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int *row = m[1];
    printf("%d %d\n", row[0], row[2]);
    return 0;
}
