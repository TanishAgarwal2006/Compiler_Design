// Feature: dynamic memory, edge cases.
// free(NULL), freed blocks are reused, blocks do not overlap, many allocations in a loop,
// realloc to a smaller size, malloc of one byte, float and char blocks, two-dimensional use of one block.
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("[free(NULL) does nothing]\n");
    int *none = NULL;
    free(none);
    printf("ok\n");

    printf("[blocks do not overlap]\n");
    int *a = (int *)malloc(4 * sizeof(int));
    int *b = (int *)malloc(4 * sizeof(int));
    for (int i = 0; i < 4; i = i + 1) { a[i] = 1; b[i] = 2; }
    int sa = 0, sb = 0;
    for (int i = 0; i < 4; i = i + 1) { sa = sa + a[i]; sb = sb + b[i]; }
    printf("%d %d\n", sa, sb);

    printf("[a freed block is reused]\n");
    free(a);
    int *c = (int *)malloc(4 * sizeof(int));
    printf("%d\n", c == a);
    free(c);
    free(b);

    printf("[many allocate/free cycles]\n");
    int checksum = 0;
    for (int round = 0; round < 50; round = round + 1) {
        int *t = (int *)malloc(8 * sizeof(int));
        for (int i = 0; i < 8; i = i + 1) t[i] = round + i;
        checksum = checksum + t[7];
        free(t);
    }
    printf("%d\n", checksum);

    printf("[realloc to a smaller size and one-byte blocks]\n");
    int *r = (int *)malloc(8 * sizeof(int));
    for (int i = 0; i < 8; i = i + 1) r[i] = i * 3;
    r = (int *)realloc(r, 2 * sizeof(int));
    printf("%d %d\n", r[0], r[1]);
    free(r);
    char *one = (char *)malloc(1);
    one[0] = 'z';
    printf("%c\n", one[0]);
    free(one);

    printf("[float block and a block used as a 2-D table]\n");
    float *f = (float *)malloc(3 * sizeof(float));
    f[0] = 0.5f; f[1] = 1.5f; f[2] = f[0] + f[1];
    printf("%f\n", f[2]);
    free(f);
    int *grid = (int *)malloc(6 * sizeof(int));
    for (int row = 0; row < 2; row = row + 1)
        for (int col = 0; col < 3; col = col + 1) grid[row * 3 + col] = row * 10 + col;
    printf("%d %d\n", grid[3 + 2], grid[1]);
    free(grid);
    return 0;
}
