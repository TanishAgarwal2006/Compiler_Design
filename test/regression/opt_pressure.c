// Covers: register pressure (20 ints and 3 floats live across calls force spills), callee-saved registers, loop with calls.
#include <stdio.h>

int bump(int x) {
    return x + 1;
}

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int main(void) {
    int v0 = 1;
    int v1 = 4;
    int v2 = 7;
    int v3 = 10;
    int v4 = 13;
    int v5 = 16;
    int v6 = 19;
    int v7 = 22;
    int v8 = 25;
    int v9 = 28;
    int v10 = 31;
    int v11 = 34;
    int v12 = 37;
    int v13 = 40;
    int v14 = 43;
    int v15 = 46;
    int v16 = 49;
    int v17 = 52;
    int v18 = 55;
    int v19 = 58;
    float fa = 1.5;
    float fb = 2.25;
    float fc = 0.5;
    int i;
    int acc = 0;
    printf("%d\n", fib(10));
    for (i = 0; i < 7; i = i + 1) {
        acc = acc + i * i + bump(i);
    }
    printf("%d\n", acc);
    printf("%d\n", v0 * 1 + v1 * 2 + v2 * 3 + v3 * 4 + v4 * 5 + v5 * 6 + v6 * 7 + v7 * 8 + v8 * 9 + v9 * 10 + v10 * 11 + v11 * 12 + v12 * 13 + v13 * 14 + v14 * 15 + v15 * 16 + v16 * 17 + v17 * 18 + v18 * 19 + v19 * 20);
    printf("%f\n", fa * fb + fc);
    return 0;
}
