// Feature: printf, edge cases.
// Extreme integers, zero and negative zero, float rounding and large/small values, char 0 and
// negative chars, empty string, string longer than a line, many arguments, unused results.
#include <stdio.h>

int main(void) {
    printf("[extreme integers]\n");
    printf("%d %d\n", 2147483647, -2147483647 - 1);
    printf("%d %d\n", 0, -0);
    printf("%d\n", 2147483647 + 1);                   // wraps

    printf("[float rounding and range]\n");
    printf("%f\n", 0.0f);
    printf("%f\n", 0.1f);
    printf("%f\n", 1.0f / 3.0f);
    printf("%f\n", 2.0f / 3.0f);
    printf("%f\n", 123456.789f);
    printf("%f\n", 0.000001f);
    printf("%f\n", 1e10f);
    printf("%f\n", -1.5e-3f);
    printf("%f\n", 0.9999999f);
    printf("%f\n", 8388608.5f);

    printf("[chars]\n");
    printf("[%c]\n", 'a' - 32);
    printf("%d\n", 'a');
    char neg = -3;
    printf("%d\n", neg);

    printf("[empty and long strings]\n");
    printf("[%s]\n", "");
    printf("%s\n", "the quick brown fox jumps over the lazy dog and keeps running to the end of the line");

    printf("[many arguments]\n");
    printf("%d %d %d %d %d %d %d %d\n", 1, 2, 3, 4, 5, 6, 7, 8);
    printf("%d %c %f %s %d\n", 5, 'x', 1.5f, "mix", -5);

    printf("[nothing to convert]\n");
    printf("");
    printf("just text\n");
    printf("%%%%\n");
    return 0;
}
