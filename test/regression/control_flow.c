// if/else, for, while, do-while, switch with fall-through, goto, break,
// continue, ternary, short-circuit operators.
#include <stdio.h>

int main(void) {
    int i, n = 0, total = 0;
    for (i = 0; i < 10; i++) {
        if (i % 2 == 0) continue;
        if (i > 7) break;
        total += i;
    }
    while (n < 3) { n++; }
    do { n--; } while (n > 0);
    switch (total) {
        case 1: printf("one\n");
        case 16: printf("sixteen\n");
        case 17: printf("seventeen\n"); break;
        default: printf("other\n");
    }
    i = 0;
loop:
    i++;
    if (i < 3) goto loop;
    printf("%d %d %d\n", total, n, i);
    printf("%d\n", (total > 5 && i == 3) ? 1 : 0);
    printf("%d\n", (total < 0 || !n));
    return 0;
}
