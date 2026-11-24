// int arithmetic, relational, bitwise and shift operators, unary operators,
// operator precedence, truncating division and modulo with negative operands.
#include <stdio.h>

int main(void) {
    int a = 17, b = 5, c = -7, d = 3;
    int r;

    r = a + b * d - a / b + a % b;
    printf("%d\n", r);
    printf("%d %d %d %d\n", a / b, a % b, c / d, c % d);
    printf("%d %d %d %d\n", -a / b, -a % b, a / -b, a % -b);
    printf("%d %d %d %d\n", a & b, a | b, a ^ b, ~a);
    printf("%d %d %d\n", a << 2, a >> 1, c >> 1);
    printf("%d %d %d %d %d %d\n", a > b, a < b, a >= 17, a <= 16, a == b, a != b);
    printf("%d %d %d\n", !a, !0, !!c);
    printf("%d %d\n", -a, +c);
    r = (a + b) * (c - d);
    printf("%d\n", r);
    r = a - b - d;
    printf("%d\n", r);
    r = a / b / 2;
    printf("%d\n", r);
    printf("%d %d\n", a + b << 1, a & b == 5);
    printf("%d\n", (r = 9, r + 1));
    r = (a, b, c);
    printf("%d\n", r);
    return 0;
}
