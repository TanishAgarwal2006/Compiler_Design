// Covers: scanf returns the number of conversions done; EOF ends a read loop.
#include <stdio.h>

int main(void) {
    int x, y, sum = 0, count = 0, r;
    while (scanf("%d", &x) == 1) {
        sum += x;
        count++;
    }
    printf("read %d numbers, sum %d\n", count, sum);
    r = scanf("%d", &x);
    printf("at EOF: %d\n", r != 1);
    return 0;
}
