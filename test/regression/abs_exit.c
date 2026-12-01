// Covers: abs (negative, zero, positive, in expressions), exit with a status from a nested call.
#include <stdio.h>
#include <stdlib.h>

void stop(int code) {
    printf("stopping with %d\n", code);
    exit(code);
}

int main(void) {
    int i;
    int sum = 0;
    for (i = -3; i <= 3; i = i + 1) {
        sum = sum + abs(i) * 10 + abs(i - 1);
    }
    printf("%d %d %d\n", abs(-7), abs(0), abs(9));
    printf("%d\n", sum);
    if (sum > 0) stop(sum % 7 + 2);
    printf("not reached\n");
    return 0;
}
