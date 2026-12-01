// char is a signed 8-bit value: narrowing on store, promotion to int in
// expressions, casts, ++ and compound assignment on char variables.
#include <stdio.h>

int main(void) {
    char c = 'A';
    char d = 200;
    char e;
    int i = 300;
    e = i;
    printf("%d %d %d\n", c, d, e);
    c = c + 1;
    printf("%c %d\n", c, c);
    c = 127;
    c++;
    printf("%d\n", c);
    d = d + d;
    i = d * 2;
    printf("%d %d\n", d, i);
    printf("%d %d\n", (char)321, (int)'a' + 1);
    c = 'a';
    printf("%c%c%c\n", c, c + 1, c + 2);
    c = 'z' - 'a';
    printf("%d\n", c);
    c += 300;
    printf("%d\n", c);
    c = -1;
    printf("%d %d\n", c, c < 0);
    e = 'x';
    i = e - 'a';
    printf("%d\n", i);
    return 0;
}
