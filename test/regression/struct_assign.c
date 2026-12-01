#include <stdio.h>

struct V { int n; float x; char c; int arr[3]; };

int main() {
    struct V a, b, c;
    int i;
    a.n = 1; a.x = 1.5; a.c = 'a';
    for (i = 0; i < 3; i++) a.arr[i] = i + 1;
    b = a;                       /* copies every member, arrays included */
    a.n = 99; a.arr[0] = 99;     /* b must not change */
    printf("%d %f %c %d %d %d\n", b.n, b.x, b.c, b.arr[0], b.arr[1], b.arr[2]);
    c = b;
    c = c;
    c.c = 'z';
    printf("%c %c %d\n", b.c, c.c, c.arr[2]);
    i = 1;
    {
        struct V list[3];
        list[0] = a;
        list[1] = b;
        list[2] = list[i - 1];
        list[i + 1] = list[i];
        printf("%d %d %d\n", list[0].n, list[1].n, list[2].n);
    }
    return 0;
}
