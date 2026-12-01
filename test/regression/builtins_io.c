// Covers: putchar, getchar (until EOF), puts (adds the newline).
#include <stdio.h>

int main(void) {
    int c;
    int n = 0;
    putchar('H');
    putchar('i');
    putchar('\n');
    puts("a line");
    c = getchar();
    while (c != -1) {
        if (c >= 'a' && c <= 'z') c = c - 32;
        putchar(c);
        n = n + 1;
        c = getchar();
    }
    printf("%d chars\n", n);
    return 0;
}
