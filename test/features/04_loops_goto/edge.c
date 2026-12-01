// Feature: loops and goto, edge cases.
// Loops that never run, empty bodies, infinite loops left by break, loop variables after the loop,
// scope of a for-declaration, goto into a loop body, goto forward over code.
#include <stdio.h>

int main(void) {
    printf("[zero iterations]\n");
    for (int i = 5; i < 5; i = i + 1) printf("never\n");
    while (0) printf("never\n");
    int ran = 0;
    do { ran = ran + 1; } while (0);
    printf("do-while ran %d time\n", ran);
    until (1) printf("never\n");

    printf("[empty parts of a for]\n");
    int i = 0;
    for (; i < 3;) i = i + 1;
    printf("i=%d\n", i);
    int j = 0;
    for (;;) { j = j + 2; if (j > 7) break; }
    printf("j=%d\n", j);
    for (i = 0; i < 1000; i = i + 1) ;                 // empty body
    printf("i=%d\n", i);

    printf("[for-declaration is local to the loop]\n");
    int x = 100;
    for (int x = 0; x < 2; x = x + 1) printf("inner x=%d ", x);
    printf("outer x=%d\n", x);

    printf("[several variables, comma in header]\n");
    for (int lo = 0, hi = 9; lo < hi; lo = lo + 3, hi = hi - 3) printf("(%d,%d) ", lo, hi);
    printf("\n");

    printf("[break and continue only affect the innermost loop]\n");
    int count = 0;
    for (int a = 0; a < 4; a = a + 1) {
        for (int b = 0; b < 4; b = b + 1) {
            if (b == 2) break;
            count = count + 1;
        }
        if (a == 1) continue;
        count = count + 10;
    }
    printf("count=%d\n", count);

    printf("[continue in while and do-while re-tests the condition]\n");
    int n = 0, odd = 0;
    while (n < 10) { n = n + 1; if (n % 2 == 0) continue; odd = odd + 1; }
    int m = 0;
    do { m = m + 1; if (m < 3) continue; break; } while (1);
    printf("odd=%d m=%d\n", odd, m);

    printf("[goto into a loop body and forward over code]\n");
    int s = 0, t = 1;
    goto inside;                                           // skips the loop initialisation
    for (t = 0; t < 3; t = t + 1) {
        s = s + 100;
inside:
        s = s + 1;
    }
    printf("s=%d\n", s);
    goto skip;
    printf("never printed\n");
skip:
    printf("end\n");
    return 0;
}
