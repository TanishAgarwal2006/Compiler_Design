// Feature: optimiser, edge cases: transformations that must NOT change behaviour.
// Side effects in code that looks dead, values changed through pointers and calls, a division that
// never runs, loop bodies that look invariant but are not, constants that overflow, recursion that is
// not a tail call, many live variables at once (register pressure).
#include <stdio.h>

int counter;
int bump(void) { counter = counter + 1; return counter; }
void set_through(int *p) { *p = 99; }

int fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }   // not a tail call: the multiply happens after

int main(void) {
    printf("[a result that is never used still has its side effect]\n");
    int ignored = bump();
    bump();
    printf("%d\n", counter);

    printf("[a variable changed through a pointer is not a constant]\n");
    int x = 1;
    set_through(&x);
    printf("%d\n", x * 2);
    int y = 5;
    int *p = &y;
    *p = *p + 1;
    printf("%d\n", y);

    printf("[a division that is never executed]\n");
    int zero = 0;
    int safe = zero != 0 ? 10 / zero : -1;
    printf("%d\n", safe);

    printf("[an expression that changes inside the loop is not invariant]\n");
    int s = 0, step = 1;
    for (int i = 0; i < 5; i = i + 1) { s = s + step * 10; step = step + 1; }
    printf("%d\n", s);

    printf("[folded constants wrap exactly like run-time arithmetic]\n");
    printf("%d %d\n", 2147483647 + 1, 65536 * 65536 + 7);
    printf("%d\n", -2147483647 - 1 - 1);
    printf("%d %d\n", 7 / -2, 7 % -2);

    printf("[recursion that is not a tail call]\n");
    printf("%d\n", fact(10));

    printf("[many live variables]\n");
    int a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8, i = 9, j = 10, k = 11, l = 12;
    int t1 = a + b, t2 = c + d, t3 = e + f, t4 = g + h, t5 = i + j, t6 = k + l;
    printf("%d\n", a * t6 + b * t5 + c * t4 + d * t3 + e * t2 + f * t1 + g + h + i + j + k + l);

    printf("[the same expression twice with a store in between]\n");
    int u = 4, w = 5;
    int first = u * w;
    u = 10;
    int second = u * w;
    printf("%d %d\n", first, second);
    return 0;
}
