// Feature: relational and logical operators, edge cases.
// Guarding a division, chains of comparisons, side effects hidden behind short-circuit, mixed types.
#include <stdio.h>

int log_count;
int note(int v) { log_count = log_count * 10 + v; return v; }   // records the order of evaluation

int main(void) {
    printf("[guard against division by zero]\n");
    int d = 0;
    int safe = d != 0 && 10 / d > 1;
    printf("%d\n", safe);
    d = 5;
    safe = d != 0 && 10 / d > 1;
    printf("%d\n", safe);

    printf("[comparison chains are left to right]\n");
    printf("%d\n", 3 > 2 > 1);                      // (3 > 2) > 1 -> 1 > 1 -> 0
    printf("%d\n", 1 < 2 < 3);                      // 1 < 3 -> 1
    printf("%d\n", 5 == 5 == 1);
    printf("%d\n", 2 != 3 != 0);

    printf("[evaluation order of && and ||]\n");
    log_count = 0;
    int r = note(1) && note(2) || note(3) && note(4);
    printf("%d %d\n", r, log_count);                // 1,2 give 1 -> || stops
    log_count = 0;
    r = note(0) && note(2) || note(3) && note(4);
    printf("%d %d\n", r, log_count);                // 0 stops &&, then 3 and 4
    log_count = 0;
    r = note(0) || note(0) || note(7);
    printf("%d %d\n", r, log_count);

    printf("[assignment inside a condition]\n");
    int x = 0;
    if ((x = 5) && x > 3) printf("x=%d\n", x);
    int y = 0;
    if (y != 0 && (y = 9)) printf("not reached\n");
    printf("y=%d\n", y);                            // the assignment never ran

    printf("[mixed types]\n");
    char c = 'x';
    float f = 0.5f;
    printf("%d\n", c > 100);
    printf("%d\n", f && c);
    printf("%d\n", f > 0.25f && f < 0.75f);
    printf("%d\n", !f);
    printf("%d\n", 0.0f || 0);
    printf("%d\n", -0.5f < 0);
    printf("%d\n", 10 / 4 == 2.5f);                 // integer division first: 2 == 2.5 is false
    printf("%d\n", 10 / 4.0f == 2.5f);

    printf("[extremes]\n");
    int max = 2147483647, min = -2147483647 - 1;
    printf("%d %d %d\n", min < max, max > min, min == min);
    printf("%d\n", max + 1 < max);                  // wrap-around makes it true
    printf("%d\n", -1 < 0);
    printf("%d\n", 0 == -0);
    return 0;
}
