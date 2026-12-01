// Covers: scanf return value with several conversions and a partial last record; != EOF loop.
#include <stdio.h>

int main(void) {
    int a, b, pairs = 0, r;
    while ((r = scanf("%d %d", &a, &b)) == 2) {
        printf("%d+%d=%d\n", a, b, a + b);
        pairs++;
    }
    printf("pairs %d last %d\n", pairs, r);
    return 0;
}
