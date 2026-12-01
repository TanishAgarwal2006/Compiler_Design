// float arithmetic, int/float mixing, casts, comparisons, unary operators.
// Values are exact in single precision, or computed only between floats,
// so gcc (which works in double for literals) prints the same digits.
#include <stdio.h>

int main(void) {
    float a = 1.5, b = 2.25, c;
    int i = 7, j;
    c = a + b;
    printf("%f\n", c);
    c = a * b - 0.5;
    printf("%f\n", c);
    c = i / 2;
    printf("%f\n", c);
    c = i / 2.0;
    printf("%f\n", c);
    c = (float)i / 2;
    printf("%f\n", c);
    j = a;
    printf("%d\n", j);
    c = -2.7;
    j = c;
    printf("%d %d\n", j, (int)(b * 4));
    printf("%d %d %d\n", a < b, a > b, a == 1.5);
    printf("%d %d %d\n", !a, !(a - a), i > a);
    c = -a;
    printf("%f %f\n", c, -b);
    a = 0.1;
    b = 0.2;
    c = a + b;
    printf("%f %f\n", c, c * 3);
    c = 1.0;
    c = c / 3;
    printf("%f %f\n", c, c * 3);
    a = 2.5;
    a++;
    a += 2;
    a *= 2;
    a -= 0.5;
    a /= 2;
    printf("%f\n", a);
    i += 1.5;
    printf("%d\n", i);
    i *= 0.5;
    printf("%d\n", i);
    i /= 3.0;
    printf("%d\n", i);
    printf("%d %d\n", (int)3.99, (int)-3.99);
    {
        char ch = 65.7;
        printf("%c\n", ch);
    }
    return 0;
}
