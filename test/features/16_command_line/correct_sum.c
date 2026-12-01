// Feature: command-line input, second program: a small calculator over the arguments (correct_sum.args).
// Typical use: count, sum, maximum, minimum and average of the numbers given on the command line.
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int n = argc - 1;
    printf("numbers: %d\n", n);
    if (n == 0) { printf("nothing to do\n"); return 0; }

    int sum = 0, max = atoi(argv[1]), min = atoi(argv[1]);
    for (int i = 1; i < argc; i = i + 1) {
        int v = atoi(argv[i]);
        sum = sum + v;
        if (v > max) max = v;
        if (v < min) min = v;
    }
    printf("sum=%d max=%d min=%d\n", sum, max, min);
    printf("average=%f\n", (float)sum / n);

    printf("[the arguments in reverse]\n");
    for (int i = argc - 1; i >= 1; i = i - 1) printf("%s ", argv[i]);
    printf("\n");
    return 0;
}
