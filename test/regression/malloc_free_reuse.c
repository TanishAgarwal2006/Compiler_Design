#include <stdio.h>
#include <stdlib.h>

int main() {
    int i, j, total = 0;
    for (i = 0; i < 2000; i++) {            /* freed blocks must be reused: 2000 x 4 KB would not fit otherwise */
        int *p = (int *)malloc(1000 * sizeof(int));
        for (j = 0; j < 1000; j += 250) p[j] = i + j;
        total += p[0] + p[750];
        free(p);
    }
    printf("%d\n", total);
    int *x = malloc(16 * sizeof(int));
    int *y = malloc(16 * sizeof(int));
    for (i = 0; i < 16; i++) { x[i] = i; y[i] = 100 + i; }
    free(x);
    int *z = malloc(16 * sizeof(int));      /* may reuse x's block; y must stay intact */
    for (i = 0; i < 16; i++) z[i] = -i;
    printf("%d %d %d\n", y[0], y[15], z[15]);
    free(y); free(z);
    return 0;
}
