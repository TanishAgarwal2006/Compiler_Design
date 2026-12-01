#include <stdio.h>

int g = 5;
int *gp;

int main() {
    int x = 10, y = 20;
    float f = 1.5, *fp = &f;
    char c = 'a', *cp = &c;
    int *p = &x;
    int *nul = NULL;

    *p = *p + 5;
    printf("%d %d\n", x, *p);
    *p += 3; (*p)++; --*p;
    printf("%d\n", x);
    p = &y;
    *p = x * 2;
    printf("%d %d\n", x, y);
    *fp = *fp * 2;
    *cp = *cp + 1;
    printf("%f %c\n", f, c);
    gp = &g;
    *gp += 10;
    printf("%d %d\n", g, *gp);
    if (!nul) printf("null\n");
    if (p) printf("not null\n");
    printf("%d %d %d\n", p == &y, p != &x, nul == NULL);
    p = nul;
    printf("%d\n", p == 0);
    {
        int x = 1;                    /* shadows x; its address is a different cell */
        int *q = &x;
        *q = 77;
        printf("%d\n", x);
    }
    printf("%d\n", x);
    return 0;
}
