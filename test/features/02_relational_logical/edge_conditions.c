// Feature: relational and logical operators, second edge program: conditions with side effects.
// Edge cases: short-circuit stops evaluation, chained comparisons, double negation, comparisons used
// as numbers, && and || mixed with ?:, conditions on pointers-free values such as chars and floats.
#include <stdio.h>

int calls = 0;
int yes(void) { calls = calls + 1; return 1; }
int no(void) { calls = calls + 1; return 0; }

int main(void) {
    printf("[short-circuit stops at the first decided operand]\n");
    int r = no() && yes();
    printf("%d calls=%d\n", r, calls);
    calls = 0;
    r = yes() || no();
    printf("%d calls=%d\n", r, calls);
    calls = 0;
    r = no() || yes() && no();
    printf("%d calls=%d\n", r, calls);

    printf("[a chained comparison compares the 0/1 result, not three values]\n");
    int a = 1, b = 5, c = 3;
    printf("%d %d %d\n", a < b < c, c < b < a, a < b == 1);

    printf("[double negation and truth values]\n");
    printf("%d %d %d %d\n", !!7, !!0, !-1, !!(2 - 2));

    printf("[comparisons as numbers]\n");
    int count = (a < b) + (b < c) + (c < b) + (a == 1);
    printf("%d\n", count);

    printf("[mixing && || and the conditional operator]\n");
    int x = 4;
    printf("%d\n", x > 3 && x < 10 ? x * 2 : x / 2);
    printf("%d\n", x < 3 || x > 10 ? 1 : 0);

    printf("[chars and floats in conditions]\n");
    char ch = 'k';
    float f = 0.25f;
    printf("%d %d %d\n", ch >= 'a' && ch <= 'z', f > 0 && f < 1, f == 0.25f);
    float zero = 0.0f;
    if (!zero && ch) printf("zero float is false, nonzero char is true\n");
    return 0;
}
