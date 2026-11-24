// Feature: arithmetic and bitwise operators, edge cases.
// Division and modulo of negative numbers, 32-bit wrap-around, shifts, extreme literals.
#include <stdio.h>

int main(void) {
    printf("[division truncates toward zero, the remainder takes the sign of the left operand]\n");
    printf("%d %d\n", 7 / 2, 7 % 2);
    printf("%d %d\n", -7 / 2, -7 % 2);
    printf("%d %d\n", 7 / -2, 7 % -2);
    printf("%d %d\n", -7 / -2, -7 % -2);
    printf("%d %d\n", 0 / 5, 0 % 5);
    printf("%d %d\n", 1 / 2, 1 % 2);
    int n = -13, d = 4;
    printf("%d\n", (n / d) * d + n % d);            // always equals n

    printf("[32-bit wrap-around]\n");
    int big = 2147483647;
    printf("%d\n", big);
    big = big + 1;
    printf("%d\n", big);                             // INT_MIN
    int small = -2147483647 - 1;
    printf("%d\n", small);
    small = small - 1;
    printf("%d\n", small);                           // INT_MAX
    int m = 65536;
    printf("%d\n", m * m);                           // 2^32 wraps to 0
    printf("%d\n", 46341 * 46341);
    printf("%d\n", -small);                          // negate INT_MAX
    int z = 0;
    printf("%d\n", -z);

    printf("[shifts]\n");
    printf("%d\n", -8 >> 1);                         // arithmetic shift keeps the sign
    printf("%d\n", -1 >> 10);
    printf("%d\n", 1 << 31);                         // the sign bit
    printf("%d\n", 1 << 0);
    printf("%d\n", 256 >> 8);
    printf("%d\n", 5 << 1 << 1);
    printf("%d\n", 100 >> 1 >> 1);
    printf("%d\n", ~0);
    printf("%d\n", ~(-1));
    printf("%d\n", ~2147483647);

    printf("[bitwise identities]\n");
    int v = 0x5A5A;
    printf("%d %d %d\n", v & 0, v | 0, v ^ 0);
    printf("%d %d\n", v ^ v, v & v);
    printf("%d\n", (v ^ 0xFFFF) ^ 0xFFFF);
    printf("%d\n", v & -v);                          // lowest set bit
    printf("%d\n", 0xFFFFFFFF);                      // wraps to -1 as an int constant
    printf("%d\n", 0x7FFFFFFF);

    printf("[char wraps on store]\n");
    char c = 127;
    c = c + 1;
    printf("%d\n", c);                               // -128
    c = 200;
    printf("%d\n", c);                               // -56
    c = -129;
    printf("%d\n", c);                               // 127
    c = 'a' + 256;
    printf("%c\n", c);
    char dd = 100;
    printf("%d\n", dd + dd);                        // computed as int, no wrap
    return 0;
}
