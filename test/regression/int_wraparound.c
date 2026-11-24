// 32-bit wrap-around of int arithmetic (expected output made with gcc -fwrapv).
#include <stdio.h>

int main(void) {
    int big = 2147483647;
    int low = -2147483647 - 1;
    int x;
    x = big + 1;
    printf("%d\n", x);
    x = big * 2;
    printf("%d\n", x);
    x = -low;
    printf("%d\n", x);
    x = low - 1;
    printf("%d\n", x);
    x = 65536;
    x = x * x;
    printf("%d\n", x);
    x = 1;
    x = x << 31;
    printf("%d\n", x);
    x = x >> 31;
    printf("%d\n", x);
    return 0;
}
