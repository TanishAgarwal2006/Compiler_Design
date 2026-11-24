// Feature: casts, sizeof, built-ins: edge cases.
// Float truncation near integers, casts of negative values, cast result in an expression,
// sizeof does not evaluate its operand, abs of the most negative int, getchar at end of input,
// exit with a status from inside a function.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int side;
int touch(void) { side = side + 1; return side; }

void stop(int code) {
    printf("stopping with %d\n", code);
    exit(code);                                      // the exit status is the return value seen by spim
}

int main(void) {
    printf("[truncation, not rounding]\n");
    printf("%d %d %d %d\n", (int)0.5f, (int)0.999f, (int)-0.5f, (int)-0.999f);
    printf("%d %d\n", (int)2147483000.0f, (int)-1.0e9f);
    printf("%d %d\n", (char)-1, (char)255);

    printf("[cast binds tighter than arithmetic]\n");
    printf("%f %f\n", (float)7 / 2, (float)(7 / 2));
    printf("%d\n", (int)3.7f + (int)3.7f);

    printf("[sizeof does not evaluate its operand]\n");
    side = 0;
    int s = sizeof(touch());
    printf("%d %d\n", s, side);

    printf("[abs and sqrt corner cases]\n");
    int most_negative = -2147483647 - 1;
    printf("%d\n", abs(most_negative));              // stays negative
    printf("%f %f\n", sqrt(0.0f), sqrt(1.0f));
    printf("%f\n", fabs(-0.0f));

    printf("[getchar at end of input returns -1]\n");
    int c = getchar();
    printf("%d\n", c);
    c = getchar();
    printf("%d\n", c);

    stop(3);
    printf("never printed\n");
    return 0;
}
