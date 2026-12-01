// Feature: printf.
// Typical use: every supported conversion (%d %i %c %s %f %%), several arguments, expressions as
// arguments, escapes, no arguments, output across several calls.
#include <stdio.h>

int main(void) {
    printf("[integers]\n");
    printf("%d\n", 42);
    printf("%i\n", -42);
    printf("%d %d %d\n", 1, 2, 3);
    printf("sum=%d product=%d\n", 6 + 4, 6 * 4);

    printf("[characters and strings]\n");
    printf("%c\n", 'Q');
    printf("%c%c%c\n", 'a', 98, 'a' + 2);
    printf("%s\n", "a string literal");
    char name[6] = "Ada";
    char *who = "Grace";
    printf("%s and %s\n", name, who);

    printf("[floats are printed with 6 decimals]\n");
    printf("%f\n", 3.14159f);
    printf("%f\n", 2.0f);
    printf("%f\n", -0.5f);
    float avg = 17 / 4.0f;
    printf("avg=%f\n", avg);

    printf("[percent sign and escapes]\n");
    printf("100%%\n");
    printf("a\tb\\c\"d\"\n");
    printf("line1\nline2\n");

    printf("[output built over several calls]\n");
    for (int i = 1; i <= 5; i = i + 1) { printf("%d", i * i); if (i < 5) printf(","); else printf("\n"); }
    printf("%s", "no newline here");
    printf("\n");
    printf("done\n");
    return 0;
}
