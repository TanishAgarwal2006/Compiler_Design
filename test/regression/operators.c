// arithmetic, relational, logical, bitwise, shift, compound, ++/--, comma.
#include <stdio.h>

int main(void) {
    int a = 17, b = 5, c;
    c = a + b * 2 - a / b + a % b;
    printf("%d\n", c);
    printf("%d %d %d %d\n", a & b, a | b, a ^ b, ~a);
    printf("%d %d\n", a << 2, a >> 1);
    printf("%d %d %d\n", a > b, a == b, a != b);
    printf("%d %d %d\n", a && b, a || 0, !a);
    a += 3; a -= 1; a *= 2; a /= 3; a %= 7;
    b <<= 2; b >>= 1; b &= 7; b |= 8; b ^= 3;
    printf("%d %d\n", a, b);
    c = a++ + ++b;
    printf("%d %d %d\n", a, b, c);
    c = (a = 1, b = 2, a + b);
    printf("%d\n", c);
    printf("%d\n", -a + +b);
    return 0;
}
