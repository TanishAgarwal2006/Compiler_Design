// Feature: float arithmetic. (float is a 32-bit IEEE single; "double" is also 32 bits here.)
// Typical use: float variables and literals, + - * /, comparison, int/float mixing, conversion by cast,
// float function parameters and results, arrays of floats, a loop with a float accumulator.
#include <stdio.h>

float average(float a, float b) { return (a + b) / 2; }
float area(float r) { return 3.0f * r * r; }

int main(void) {
    printf("[arithmetic]\n");
    float a = 7.5f, b = 2.0f;
    printf("%f %f %f %f\n", a + b, a - b, a * b, a / b);
    printf("%f\n", -a);
    printf("%f\n", a + b * 2 - a / b);               // same precedence rules as int

    printf("[mixing int and float]\n");
    int n = 3;
    printf("%f\n", n + 0.5f);
    printf("%f\n", (float)(n / 2));                // integer division first, then converted
    printf("%f\n", n / 2.0f);
    float f = n;                                     // int to float
    int back = 9.99f;                                // float to int truncates
    printf("%f %d\n", f, back);

    printf("[conversion by cast]\n");
    printf("%d %d\n", (int)3.99f, (int)-3.99f);
    printf("%f\n", (float)7 / 2);

    printf("[comparison]\n");
    printf("%d %d %d\n", a > b, a == 7.5f, 0.1f + 0.2f == 0.3f);

    printf("[functions and arrays]\n");
    printf("%f %f\n", average(3, 4), area(2.0f));
    float w[4] = {0.5f, 1.5f, 2.5f, 3.5f};
    float sum = 0;
    for (int i = 0; i < 4; i = i + 1) sum = sum + w[i];
    printf("%f %f\n", sum, sum / 4);

    printf("[accumulating in a loop]\n");
    float x = 0;
    for (int i = 0; i < 10; i = i + 1) x = x + 0.25f;
    printf("%f\n", x);
    return 0;
}
