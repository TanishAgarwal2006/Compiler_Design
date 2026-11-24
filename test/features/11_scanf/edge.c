// Feature: scanf, edge cases (input: edge.in).
// Reading until end of input, scanf returns -1 at the end, extra white space and blank lines,
// a loop that sums values, a value that fills a whole buffer, reading after the end.
#include <stdio.h>

int main(void) {
    printf("[read numbers until end of input]\n");
    int x, n = 0, sum = 0, max = -2147483647;
    while (scanf("%d", &x) == 1) {
        n = n + 1;
        sum = sum + x;
        if (x > max) max = x;
    }
    printf("count=%d sum=%d max=%d\n", n, sum, max);

    printf("[at the end of input scanf returns -1 and leaves the variable alone]\n");
    int keep = 77;
    int r = scanf("%d", &keep);
    printf("%d %d\n", r, keep);
    r = scanf("%d", &keep);
    printf("%d %d\n", r, keep);

    printf("[a string stops at white space]\n");
    char w[8];
    r = scanf("%s", w);
    printf("%d\n", r);
    return 0;
}
