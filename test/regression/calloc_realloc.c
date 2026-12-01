#include <stdio.h>
#include <stdlib.h>

int main() {
    int i, n = 4;
    int *a = (int *)calloc(n, sizeof(int));
    int s = 0;
    for (i = 0; i < n; i++) s += a[i];
    printf("%d\n", s);
    for (i = 0; i < n; i++) a[i] = i + 1;
    a = (int *)realloc(a, 8 * sizeof(int));        /* grows: the old contents are kept */
    for (i = n; i < 8; i++) a[i] = (i + 1) * 10;
    for (i = 0; i < 8; i++) printf("%d ", a[i]);
    printf("\n");
    a = (int *)realloc(a, 2 * sizeof(int));        /* shrinks: still the first values */
    printf("%d %d\n", a[0], a[1]);
    free(a);
    int *b = (int *)realloc(NULL, 3 * sizeof(int));  /* realloc(NULL, n) is malloc(n) */
    b[0] = 7; b[2] = 9;
    printf("%d %d\n", b[0], b[2]);
    free(b);
    int *dirty = malloc(16 * sizeof(int));
    for (i = 0; i < 16; i++) dirty[i] = 99;
    free(dirty);
    int *clean = (int *)calloc(16, sizeof(int));   /* may reuse the dirty block: must be zeroed */
    s = 0;
    for (i = 0; i < 16; i++) s += clean[i];
    printf("%d\n", s);
    char *t = (char *)calloc(5, 1);
    printf("%d %d\n", t[0], t[4]);
    return 0;
}
