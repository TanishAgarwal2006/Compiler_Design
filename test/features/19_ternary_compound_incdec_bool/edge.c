// Feature: ternary, compound assignment, ++/--, bool: edge cases.
// The unchosen ternary branch is not evaluated, mixed types in ?:, compound assignment evaluates the
// subscript once, ++ on char/float/pointer/array element, bool conversion of large and negative values,
// chains of assignments.
#include <stdio.h>
#include <stdbool.h>

int calls;
int counted(int v) { calls = calls + 1; return v; }

int main(void) {
    printf("[the other branch is never evaluated]\n");
    calls = 0;
    int r = 1 ? counted(10) : counted(20);
    printf("%d calls=%d\n", r, calls);
    r = 0 ? counted(10) : counted(20);
    printf("%d calls=%d\n", r, calls);

    printf("[mixed int and float branches]\n");
    float f = 1 ? 2 : 3.5f;
    printf("%f %f\n", f, 0 ? 1 : 2.5f);

    printf("[compound assignment evaluates the subscript once]\n");
    calls = 0;
    int v[3] = {5, 6, 7};
    v[counted(1)] += 100;
    printf("%d %d calls=%d\n", v[0], v[1], calls);

    printf("[++ on other types]\n");
    char c = 'a';
    c++;
    float g = 1.5f;
    g++;
    int arr[3] = {10, 20, 30};
    int *p = arr;
    p++;
    arr[0]++;
    --arr[2];
    printf("%c %f %d %d %d\n", c, g, *p, arr[0], arr[2]);

    printf("[++ wraps like any int]\n");
    int big = 2147483647;
    big++;
    char ch = 127;
    ch++;
    printf("%d %d\n", big, ch);

    printf("[bool conversion]\n");
    bool b1 = -7, b2 = 256, b3 = 0.5f;
    printf("%d %d %d\n", b1, b2, b3);
    bool t = true;
    t++;                                            // 1 + 1 = 2 is stored as 1
    printf("%d\n", t);

    printf("[chained assignment]\n");
    int a, b, d;
    a = b = d = 4;
    a += b -= 1;                                    // b becomes 3, then a becomes 7
    printf("%d %d %d\n", a, b, d);
    printf("%d\n", (a = 2) + (b = 3));
    return 0;
}
