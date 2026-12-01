// Feature: command-line input (argc, argv, atoi).
// Run with: spim -quiet -file correct.s 10 20 30   (the arguments are in correct.args)
// argc counts the program name too, argv[1] is the first argument, atoi converts text to int.
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("argc=%d\n", argc);

    printf("[each argument as text]\n");
    for (int i = 1; i < argc; i = i + 1)
        printf("arg %d: %s first=%c\n", i, argv[i], argv[i][0]);

    printf("[atoi]\n");
    int total = 0;
    for (int i = 1; i < argc; i = i + 1) total = total + atoi(argv[i]);
    printf("total=%d\n", total);

    printf("[use an argument as a count]\n");
    int n = atoi(argv[1]);
    for (int i = 0; i < n / 5; i = i + 1) printf("*");
    printf("\n");
    return 0;
}
