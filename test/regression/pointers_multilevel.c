#include <stdio.h>

void setp(int **pp, int *target) { *pp = target; }

int main() {
    int a = 1, b = 2, i;
    int m[3] = {5, 6, 7}, n[3] = {8, 9, 10};
    int *p = &a, *q;
    int **pp = &p;
    int ***ppp = &pp;
    int *rows[2];

    **pp = 123;
    printf("%d %d\n", a, ***ppp);
    *pp = &b;
    **pp += 40;
    printf("%d %d %d\n", a, b, *p);
    setp(&q, m);
    printf("%d %d\n", q[0], q[2]);
    setp(&p, &a);
    *p = 9;
    printf("%d\n", a);
    rows[0] = m; rows[1] = n;
    for (i = 0; i < 2; i++) printf("%d %d | ", rows[i][0], rows[i][2]);
    printf("\n");
    rows[1][1] = 99; **rows = -1; *(*(rows + 1) + 2) = 55;
    printf("%d %d %d\n", m[0], n[1], n[2]);
    pp = rows;
    printf("%d %d\n", **pp, (*(pp + 1))[1]);
    p = (a > 3) ? &a : &b;
    printf("%d\n", *p);
    return 0;
}
