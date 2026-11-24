// Feature: scanf, second program: reading until the end of the input (stdin file: correct_loop.in).
// Typical use: a loop that stops when scanf returns less than one conversion; sum, count, maximum, minimum;
// then a second loop reading words.
#include <stdio.h>

int main(void) {
    printf("[numbers until end of the first line group]\n");
    int count, sum = 0, v, max, min;
    scanf("%d", &count);
    scanf("%d", &max);
    min = max;
    sum = max;
    for (int i = 1; i < count; i = i + 1) {
        scanf("%d", &v);
        sum = sum + v;
        if (v > max) max = v;
        if (v < min) min = v;
    }
    printf("count=%d sum=%d max=%d min=%d\n", count, sum, max, min);

    printf("[words until end of input]\n");
    char word[16];
    int words = 0, letters = 0;
    while (scanf("%s", word) == 1) {
        int len = 0;
        while (word[len] != 0) len = len + 1;
        words = words + 1;
        letters = letters + len;
        printf("%d: %s (%d)\n", words, word, len);
    }
    printf("words=%d letters=%d\n", words, letters);
    printf("[after the end of input]\n");
    printf("%d\n", scanf("%d", &v));
    return 0;
}
