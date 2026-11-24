// Feature: optimiser (-O1 and -O2). The output must be identical at -O0, -O1 and -O2.
// Each section gives the optimiser something to do: folding, propagation, dead code, jump threading,
// common sub-expressions, loop-invariant code, inlining of small functions, tail calls.
// See the effect with: bin/compiler correct.c -O2 --stats   and   --opt-tac
#include <stdio.h>

int small_add(int a, int b) { return a + b; }            // small leaf: candidate for inlining
int square(int x) { return x * x; }

int sum_to(int n, int acc) {                              // tail call: becomes a loop at -O2
    if (n == 0) return acc;
    return sum_to(n - 1, acc + n);
}

int main(void) {
    printf("[constant folding and propagation]\n");
    int a = 2 + 3 * 4;
    int b = a * 2;
    int c = (b - 4) / 2 + (1 << 4);
    printf("%d %d %d\n", a, b, c);
    float f = 1.5f * 2 + 0.25f;
    printf("%f\n", f);

    printf("[dead code]\n");
    int unused = a * 1000;
    int zero = 0;
    if (zero) printf("never printed\n");
    if (1) printf("always printed\n"); else printf("never printed\n");
    while (0) printf("never printed\n");

    printf("[common sub-expressions and loop-invariant code]\n");
    int x = 7, y = 9, total = 0;
    int v[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i = i + 1) total = total + v[i] * (x * y) + (x * y);
    printf("%d\n", total);
    int t = (x + y) * (x + y) - (x + y);
    printf("%d\n", t);

    printf("[inlining]\n");
    printf("%d %d\n", small_add(3, 4), square(small_add(1, 2)));
    int acc = 0;
    for (int i = 0; i < 6; i = i + 1) acc = small_add(acc, square(i));
    printf("%d\n", acc);

    printf("[tail call turned into a loop]\n");
    printf("%d\n", sum_to(1000, 0));

    printf("[jump threading: branches to branches]\n");
    int k = 3, r = 0;
    if (k > 2) { if (k > 1) { if (k > 0) r = 1; } }
    printf("%d\n", r);
    return 0;
}
