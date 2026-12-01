// Feature: command-line input, edge cases.
// Run with: spim -quiet -file edge.s -42 007 abc 12x 2147483647   (arguments in edge.args)
// Negative numbers, leading zeros, text that is not a number, digits followed by text, largest int.
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("argc=%d\n", argc);
    for (int i = 1; i < argc; i = i + 1) printf("%s -> %d\n", argv[i], atoi(argv[i]));

    printf("[characters of an argument]\n");
    char *a = argv[3];
    printf("%c%c%c %d\n", a[0], a[1], a[2], a[3]);      // the string ends with a zero

    printf("[argument arithmetic]\n");
    printf("%d\n", atoi(argv[1]) + atoi(argv[2]));
    printf("%d\n", atoi(argv[5]) + 1);                    // wraps around
    return 0;
}
