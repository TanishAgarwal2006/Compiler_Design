// int and char arrays, multi-dimensional arrays, initializer lists,
// inferred sizes, string initializers.
#include <stdio.h>

int g[2][3] = {{1, 2, 3}, {4, 5, 6}};

int main(void) {
    int a[3] = {10, 20, 30};
    int b[] = {1, 2, 3, 4};
    int m[2][2] = {{1, 2}, {3, 4}};
    int flat[2][3] = {1, 2, 3, 4, 5, 6};
    int cube[2][2][2];
    char s[] = "hello";
    char t[10] = "hi";
    int i, j, k;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            for (k = 0; k < 2; k++)
                cube[i][j][k] = i * 4 + j * 2 + k;
    a[1] += b[2];
    m[1][0] = g[1][2] + flat[1][1];
    printf("%d %d %d %d\n", a[1], m[1][0], cube[1][1][1], b[3]);
    printf("%s %s %c\n", s, t, s[1]);
    return 0;
}
