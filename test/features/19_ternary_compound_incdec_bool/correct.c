// Feature: ternary ?:, compound assignment (+= -= *= /= %= &= |= ^= <<= >>=), ++ and --, bool.
// Typical use: min/max, accumulate, counters in loops, prefix versus postfix, bool flags.
#include <stdio.h>
#include <stdbool.h>

int main(void) {
    printf("[ternary]\n");
    int a = 7, b = 3;
    int max = a > b ? a : b;
    int abs_diff = a > b ? a - b : b - a;
    printf("%d %d\n", max, abs_diff);
    printf("%s\n", a % 2 == 0 ? "even" : "odd");
    printf("%d\n", a > 5 ? (b > 5 ? 1 : 2) : 3);       // nested

    printf("[compound assignment]\n");
    int x = 10;
    x += 5;  printf("%d ", x);
    x -= 3;  printf("%d ", x);
    x *= 2;  printf("%d ", x);
    x /= 4;  printf("%d ", x);
    x %= 4;  printf("%d\n", x);
    int bits = 12;
    bits &= 10;  printf("%d ", bits);
    bits |= 5;   printf("%d ", bits);
    bits ^= 3;   printf("%d ", bits);
    bits <<= 2;  printf("%d ", bits);
    bits >>= 1;  printf("%d\n", bits);
    int v[3] = {1, 2, 3};
    v[1] += 10;
    v[2] *= v[1];
    printf("%d %d %d\n", v[0], v[1], v[2]);

    printf("[++ and --]\n");
    int i = 5;
    printf("%d ", i++);                                 // value, then increment
    printf("%d ", i);
    printf("%d ", ++i);                                 // increment, then value
    printf("%d ", i--);
    printf("%d ", --i);
    printf("%d\n", i);
    int n = 0;
    for (int k = 0; k < 5; k++) n += k;
    printf("%d\n", n);

    printf("[bool is normalised to 0 or 1]\n");
    bool flag = true;
    bool other = 5;
    bool none = 0;
    printf("%d %d %d\n", flag, other, none);
    other = other - 5;
    printf("%d %d\n", other, !flag);
    bool both = flag && !none;
    printf("%d\n", both);
    return 0;
}
