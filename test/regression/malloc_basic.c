#include <stdio.h>
#include <stdlib.h>

int main() {
    int n = 6, i;
    int *a = (int *)malloc(n * sizeof(int));
    float *f = malloc(3 * sizeof(float));
    char *s = malloc(8);
    int **grid;
    for (i = 0; i < n; i++) a[i] = i * i;
    f[0] = 1.5; f[1] = f[0] * 2; f[2] = f[1] + 0.25;
    s[0] = 'o'; s[1] = 'k'; s[2] = 0;
    printf("%d %d %d\n", a[0], a[3], a[5]);
    printf("%f %f %f\n", f[0], f[1], f[2]);
    printf("%s\n", s);
    grid = (int **)malloc(3 * sizeof(int *));      /* a 3 x 4 table built from separate rows */
    for (i = 0; i < 3; i++) {
        int j;
        grid[i] = (int *)malloc(4 * sizeof(int));
        for (j = 0; j < 4; j++) grid[i][j] = i * 4 + j;
    }
    printf("%d %d %d\n", grid[0][0], grid[1][2], grid[2][3]);
    for (i = 0; i < 3; i++) free(grid[i]);
    free(grid);
    free(a); free(f); free(s);
    int *b = malloc(4);
    int *c = malloc(4);
    b[0] = 5; c[0] = 6;
    printf("%d %d %d\n", b[0], c[0], b != c);
    free(NULL);
    return 0;
}
