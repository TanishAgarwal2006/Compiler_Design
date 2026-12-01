// ++ and -- (prefix and postfix), compound assignment, chained assignment,
// assignment used as a value, on int, char and float variables.
#include <stdio.h>

int main(void) {
    int a = 5, b, c;
    b = a++;
    c = ++a;
    printf("%d %d %d\n", a, b, c);
    b = a--;
    c = --a;
    printf("%d %d %d\n", a, b, c);
    a++;
    ++a;
    a--;
    --a;
    printf("%d\n", a);
    a = 10;
    a += 5;
    a -= 3;
    a *= 4;
    a /= 5;
    a %= 7;
    printf("%d\n", a);
    a = 6;
    a <<= 3;
    a >>= 1;
    a &= 29;
    a |= 64;
    a ^= 5;
    printf("%d\n", a);
    a = b = c = 3;
    printf("%d %d %d\n", a, b, c);
    a = (b = 4) + (c = 5);
    printf("%d %d %d\n", a, b, c);
    a = 3;
    b = a++ * 2 + 1;
    printf("%d %d\n", a, b);
    {
        char ch = 'a';
        float f = 1.5;
        float g;
        ch++;
        ch += 2;
        f++;
        f += 2;
        f *= 2;
        f -= 0.5;
        f /= 2;
        g = f--;
        printf("%c %f %f\n", ch, f, g);
    }
    return 0;
}
