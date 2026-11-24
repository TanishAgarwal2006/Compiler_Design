// Feature: char values, string literals, char arrays, char* parameters.
// Typical use: escapes, %c and %s, walking a string, own strlen/copy/reverse, puts and putchar.
#include <stdio.h>

int length(char *s) {
    int n = 0;
    while (s[n] != 0) n = n + 1;
    return n;
}

void copy(char *dst, char *src) {
    int i = 0;
    while (src[i] != 0) { dst[i] = src[i]; i = i + 1; }
    dst[i] = 0;                                       // terminating zero
}

void reverse(char *s) {
    int i = 0, j = length(s) - 1;
    while (i < j) { char t = s[i]; s[i] = s[j]; s[j] = t; i = i + 1; j = j - 1; }
}

int count(char *s, char c) {
    int n = 0;
    for (int i = 0; s[i]; i = i + 1) if (s[i] == c) n = n + 1;
    return n;
}

int main(void) {
    printf("[string literal and char array]\n");
    char word[8] = "hello";
    char *lit = "world";
    printf("%s %s %d %d\n", word, lit, length(word), length(lit));
    word[0] = 'J';
    printf("%s %c %c\n", word, lit[1], word[4]);

    printf("[copy and reverse]\n");
    char buf[16];
    copy(buf, "compiler");
    printf("%s\n", buf);
    reverse(buf);
    printf("%s\n", buf);
    printf("%d %d\n", count("banana", 'a'), count(buf, 'z'));

    printf("[escape sequences]\n");
    printf("tab[\t] quote[\"] backslash[\\] percent[%%] apostrophe[\']\n");
    printf("%c%c%c\n", 72, 105, 33);
    printf("%d %d %d\n", '\n', '\t', '\0');
    printf("%d %d\n", '\\', '\'');
    printf("hex: \x41\x42\n");                         // hex escapes

    printf("[puts and putchar]\n");
    puts("puts adds a newline");
    putchar('x'); putchar('y'); putchar(10);
    return 0;
}
