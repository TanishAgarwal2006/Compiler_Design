// Feature: casts, sizeof and built-in functions (abs, sqrt, fabs, putchar, getchar, puts, exit).
// Typical use: float to int and back, char to int, sizeof of types and arrays, math helpers, simple output.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void) {
    printf("[casts]\n");
    float f = 7.9f;
    int n = 7;
    printf("%d %d\n", (int)f, (int)-f);
    printf("%f %f\n", (float)n, (float)n / 2);
    printf("%d %c\n", (int)'A', (char)66);
    printf("%d\n", (int)(f * 2));
    printf("%d\n", (char)321);                       // narrowed to a byte

    printf("[sizeof]\n");
    int arr[10];
    char text[7];
    float fl[3];
    printf("%d %d %d\n", sizeof(int), sizeof(char), sizeof(float));
    printf("%d %d %d\n", sizeof(arr), sizeof(text), sizeof(fl));
    printf("%d\n", sizeof(arr) / sizeof(arr[0]));
    printf("%d\n", sizeof(n));                       // size of an expression's type

    printf("[abs, fabs, sqrt]\n");
    printf("%d %d %d\n", abs(-5), abs(5), abs(0));
    printf("%f %f\n", fabs(-2.5f), fabs(2.5f));
    printf("%f %f\n", sqrt(9.0f), sqrt(2.0f));

    printf("[putchar, puts, getchar]\n");
    putchar('o'); putchar('k'); putchar('\n');
    puts("a line");
    int c = getchar();                               // reads one character from stdin
    printf("read %d\n", c);

    printf("[exit stops the program at once]\n");
    exit(0);
    printf("never printed\n");
    return 0;
}
