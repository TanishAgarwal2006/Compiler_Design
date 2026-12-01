// Feature: char and strings, edge cases.
// Empty string, one-character string, string exactly filling an array, char arithmetic and
// comparison, signed char, pointer reassigned to another string, string compare by hand.
#include <stdio.h>

int same(char *a, char *b) {
    int i = 0;
    while (a[i] != 0 && a[i] == b[i]) i = i + 1;
    return a[i] == b[i];
}

int main(void) {
    printf("[empty and one-character strings]\n");
    char empty[1] = "";
    char one[2] = "x";
    char *e2 = "";
    printf("[%s] [%s] [%s]\n", empty, one, e2);
    printf("%d %d\n", empty[0], one[1]);

    printf("[string exactly fills the array]\n");
    char full[4] = "abc";                              // 3 characters + terminating zero
    printf("%s %d\n", full, full[3]);
    char nozero[3] = {'a', 'b', 'c'};                  // no terminator, print by index only
    printf("%c%c%c\n", nozero[0], nozero[1], nozero[2]);

    printf("[char arithmetic and comparison]\n");
    char c = 'a';
    c = c + 2;
    printf("%c %d\n", c, c - 'a');
    printf("%d %d %d\n", 'a' < 'b', 'Z' < 'a', '0' < '9');
    char lower = 'q';
    printf("%c\n", lower - 'a' + 'A');                 // to upper case
    char d = 'a';
    d++;
    d += 1;
    printf("%c\n", d);

    printf("[char is signed]\n");
    char big = 200;
    char neg = -5;
    printf("%d %d %d\n", big, neg, neg < 0);
    printf("%d\n", big + 56);                          // promoted to int before adding

    printf("[a char* can point at different strings]\n");
    char *p = "first";
    printf("%s\n", p);
    p = "second";
    printf("%s %c\n", p, p[5]);
    char local[6] = "third";
    p = local;
    printf("%s\n", p);

    printf("[comparing strings by hand]\n");
    printf("%d %d %d %d\n", same("abc", "abc"), same("abc", "abd"), same("", ""), same("ab", "abc"));
    return 0;
}
