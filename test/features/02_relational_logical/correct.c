// Feature: relational and logical operators.
// Typical use: every comparison, && || ! as values and as conditions, short-circuit evaluation.
#include <stdio.h>

int calls;
int touch(int v) { calls = calls + 1; return v; }   // counts how often it is evaluated

int is_leap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int main(void) {
    int a = 3, b = 7;

    printf("[relational operators give 0 or 1]\n");
    printf("%d %d %d\n", a < b, a <= b, a > b);
    printf("%d %d %d\n", a >= b, a == b, a != b);
    printf("%d %d\n", a == 3, 3 == a);
    printf("%d %d\n", 'a' < 'b', 'A' < 'a');
    printf("%d\n", 2.5f < 3);

    printf("[logical operators]\n");
    printf("%d %d %d\n", 1 && 1, 1 && 0, 0 && 0);
    printf("%d %d %d\n", 1 || 0, 0 || 0, 0 || 1);
    printf("%d %d\n", !0, !1);
    printf("%d %d %d\n", !5, !-1, !!7);               // any non-zero value is true, result is 1
    printf("%d\n", 5 && 9);                            // 1, not 9
    printf("%d\n", 0 || 9);                            // 1, not 9
    printf("%d\n", a < b && b < 10);
    printf("%d\n", a > b || b > 5);
    printf("%d\n", !(a < b));

    printf("[precedence: ! then relational then && then ||]\n");
    printf("%d\n", 1 || 0 && 0);                       // && binds tighter than ||
    printf("%d\n", (1 || 0) && 0);
    printf("%d\n", !0 == 1);
    printf("%d\n", a + 1 > b - 3);
    printf("%d\n", 1 < 2 == 1);                        // relational before equality

    printf("[short-circuit]\n");
    calls = 0;
    int r = 0 && touch(1);
    printf("%d calls=%d\n", r, calls);                 // right side skipped
    r = 1 || touch(1);
    printf("%d calls=%d\n", r, calls);                 // right side skipped
    r = 1 && touch(5);
    printf("%d calls=%d\n", r, calls);                 // evaluated
    r = 0 || touch(0);
    printf("%d calls=%d\n", r, calls);                 // evaluated
    r = touch(0) && touch(1) && touch(1);
    printf("%d calls=%d\n", r, calls);                 // stops after the first

    printf("[conditions]\n");
    if (a < b && b < 100) printf("both\n");
    if (a > b || b == 7) printf("either\n");
    if (!(a == b)) printf("different\n");
    int count = 0;
    for (int y = 1896; y <= 1912; y = y + 1) if (is_leap(y)) count = count + 1;
    printf("leap years: %d\n", count);
    printf("%d %d %d %d\n", is_leap(1900), is_leap(2000), is_leap(2024), is_leap(2023));
    return 0;
}
