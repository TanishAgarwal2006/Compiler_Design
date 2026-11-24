// Feature: arithmetic and bitwise operators on int and char.
// Typical use: every operator, precedence, associativity, mixed char/int, compound results.
#include <stdio.h>

int square(int x) { return x * x; }

int main(void) {
    int a = 17, b = 5;

    printf("[basic arithmetic]\n");
    printf("%d %d %d %d %d\n", a + b, a - b, a * b, a / b, a % b);
    printf("%d %d\n", -a, +b);
    printf("%d\n", a + b * 2 - a / b);            // * / before + -
    printf("%d\n", (a + b) * (a - b));
    printf("%d\n", 100 - 20 - 5);                   // left associative
    printf("%d\n", 100 / 10 / 5);
    printf("%d\n", 2 + 3 * 4 % 5);                  // * / % share one level, left to right

    printf("[bitwise]\n");
    int x = 12, y = 10;                              // 1100 and 1010
    printf("%d %d %d %d\n", x & y, x | y, x ^ y, ~x);
    printf("%d %d\n", x << 2, x >> 2);
    printf("%d\n", 1 << 10);
    printf("%d\n", 0xFF & 0x0F);
    printf("%d\n", 0x10 | 0x01);
    printf("%d\n", 077 ^ 0x3F);                     // octal and hex literals
    printf("%d\n", 0b1010 + 0b0101);                // binary literal
    printf("%d\n", x & y | 1);                      // & binds tighter than |
    printf("%d\n", x | y & 1);
    printf("%d\n", x ^ y & 6);                      // & tighter than ^
    printf("%d\n", 1 + 2 << 3);                     // + tighter than <<
    printf("%d\n", 5 & 3 == 3);                     // == tighter than &

    printf("[char arithmetic]\n");
    char c = 'a';
    printf("%d %c\n", c + 1, c + 1);
    printf("%c%c%c\n", 'A', 'A' + 1, 'A' + 2);
    printf("%d\n", 'z' - 'a');
    printf("%d\n", '9' - '0');

    printf("[function results in expressions]\n");
    printf("%d\n", square(a) - square(b));
    printf("%d\n", square(square(3)));

    printf("[unary]\n");
    printf("%d %d %d\n", -(-5), - -5, ~~7);
    printf("%d\n", -a * -b);
    printf("%d\n", 10 - -3);
    return 0;
}
