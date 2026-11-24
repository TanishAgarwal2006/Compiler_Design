// Feature: scanf (input comes from stdin: spim -quiet -file prog.s < correct.in).
// Typical use: %d %f %c %s, several values in one call, values separated by spaces and newlines,
// the return value, reading into array elements.
#include <stdio.h>

int main(void) {
    printf("[int, float, char, string]\n");
    int n;
    float f;
    char c, word[16];
    scanf("%d %f %c %s", &n, &f, &c, word);
    printf("%d %f %c %s\n", n, f, c, word);

    printf("[values on separate lines]\n");
    int a, b;
    scanf("%d", &a);
    scanf("%d", &b);
    printf("%d + %d = %d\n", a, b, a + b);

    printf("[return value is the number of conversions]\n");
    int x, y;
    int got = scanf("%d %d", &x, &y);
    printf("%d: %d %d\n", got, x, y);

    printf("[read into array elements]\n");
    int v[3];
    for (int i = 0; i < 3; i = i + 1) scanf("%d", &v[i]);
    printf("%d %d %d\n", v[0], v[1], v[2]);

    printf("[negative numbers and a character after them]\n");
    int neg;
    char after;
    scanf("%d %c", &neg, &after);
    printf("%d %c\n", neg, after);
    return 0;
}
