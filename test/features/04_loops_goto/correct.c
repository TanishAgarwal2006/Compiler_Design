// Feature: for, while, do-while, until, do-until, break, continue, goto.
// Typical use: counting, accumulating, searching, nested loops, labelled jumps.
#include <stdio.h>

int main(void) {
    printf("[for]\n");
    int sum = 0;
    for (int i = 1; i <= 10; i = i + 1) sum = sum + i;
    printf("%d\n", sum);
    for (int i = 10; i > 0; i = i - 3) printf("%d ", i);
    printf("\n");

    printf("[while and do-while]\n");
    int n = 1;
    while (n < 100) n = n * 2;
    printf("%d\n", n);
    int k = 10;
    do { printf("k=%d ", k); k = k + 1; } while (k < 10);      // body runs once
    printf("\n");

    printf("[until and do-until: loop while the condition is false]\n");
    int u = 0;
    until (u == 4) { printf("u%d ", u); u = u + 1; }
    printf("\n");
    int w = 5;
    do { printf("w%d ", w); w = w - 1; } until (w < 3);
    printf("\n");

    printf("[break and continue]\n");
    for (int i = 0; i < 20; i = i + 1) {
        if (i % 2 == 0) continue;
        if (i > 9) break;
        printf("%d ", i);
    }
    printf("\n");

    printf("[nested loops]\n");
    for (int r = 1; r <= 3; r = r + 1) {
        for (int c = 1; c <= 3; c = c + 1) printf("%d ", r * c);
        printf("\n");
    }
    int found = -1;
    for (int a = 1; a < 10 && found < 0; a = a + 1)
        for (int b = a; b < 10; b = b + 1)
            if (a * b == 24) { found = a * 10 + b; break; }
    printf("first pair with product 24: %d\n", found);

    printf("[goto]\n");
    int g = 0;
again:
    g = g + 1;
    if (g < 3) goto again;
    printf("g=%d\n", g);
    for (int i = 0; i < 5; i = i + 1)
        for (int j = 0; j < 5; j = j + 1)
            if (i * j == 6) goto done;
done:
    printf("left both loops\n");
    return 0;
}
