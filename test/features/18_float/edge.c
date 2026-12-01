// Feature: float, edge cases.
// Rounding of printed values, precision limits of a 32-bit float, tiny and huge values, negative zero,
// compound assignment and ++ on floats, conversion of out-of-range small values, sqrt/fabs built-ins.
#include <stdio.h>
#include <math.h>

int main(void) {
    printf("[printed with six decimals, rounded]\n");
    printf("%f\n", 0.1234567f);
    printf("%f\n", 2.5f);
    printf("%f\n", 1.0f / 3);
    printf("%f\n", 100.0f / 3);
    printf("%f\n", 0.0000005f);

    printf("[32-bit precision]\n");
    float big = 16777216.0f;                         // 2^24: adding 1 is lost
    printf("%f\n", big + 1.0f);
    float eps = 1.0f;
    int steps = 0;
    while (1.0f + eps / 2 > 1.0f) { eps = eps / 2; steps = steps + 1; }
    printf("%d\n", steps);                           // 23 halvings for a float

    printf("[sign and zero]\n");
    float z = 0.0f;
    printf("%f %f %d\n", z, -z, z == -z);
    printf("%f\n", fabs(-2.5f));

    printf("[compound assignment and increments]\n");
    float v = 1.5f;
    v += 2;
    v *= 2;
    v -= 0.5f;
    v /= 4;
    v++;
    printf("%f\n", v);

    printf("[float to int and back]\n");
    printf("%d %d %d\n", (int)0.99f, (int)-0.99f, (int)1e9f);
    int i = 123456789;
    float lossy = i;                                 // not exactly representable
    printf("%d\n", (int)lossy);

    printf("[square root]\n");
    printf("%f %f\n", sqrt(16.0f), sqrt(2.0f));
    return 0;
}
