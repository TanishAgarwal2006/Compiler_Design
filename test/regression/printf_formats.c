// printf lowering: literal text, %d %c %f %s %%, escapes, adjacent conversions.
#include <stdio.h>

int main(void) {
    int n = -5;
    char c = 'q';
    float f = 3.25;
    printf("plain text only\n");
    printf("%d\n", 42);
    printf("%c%c%c\n", 'a', 98, 'c');
    printf("%f\n", 2.5);
    printf("%s|%s\n", "left", "right");
    printf("100%%\n");
    printf("tab\there \"quoted\" back\\slash\n");
    printf("%d%d%d\n", 1, 2, 3);
    printf("");
    printf("%d", n);
    printf("\n");
    printf("n=%d c=%c f=%f done\n", n, c, f);
    printf("%s %s\n", "same", "same");
    return 0;
}
