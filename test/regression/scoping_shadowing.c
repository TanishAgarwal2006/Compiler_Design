// Scopes: a local shadows a global, an inner block shadows an outer local,
// and a parameter shadows a global.
#include <stdio.h>

int x = 100;

int shadow(int x) {
    int y = x + 1;
    {
        int y = 50;
        y = y + x;
        printf("inner y = %d\n", y);
    }
    return y;
}

int main(void) {
    int x = 5;
    printf("%d\n", shadow(x));
    {
        int x = 7;
        printf("%d\n", x);
    }
    printf("%d\n", x);
    return 0;
}
