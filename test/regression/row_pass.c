#include <stdio.h>

int rowsum(int r[], int n) { int s = 0, i; for (i = 0; i < n; i++) s += r[i]; return s; }
void fill(int *r, int n, int v) { int i; for (i = 0; i < n; i++) r[i] = v + i; }
void scale(float r[], int n, float k) { int i; for (i = 0; i < n; i++) r[i] *= k; }
int cube_cell(int c[][3], int i, int j) { return c[i][j]; }

int main() {
    int m[3][4], i, j;
    float f[2][3];
    int c[2][2][3];
    char names[3][8];
    for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) m[i][j] = i * 10 + j;
    printf("%d %d %d\n", rowsum(m[0], 4), rowsum(m[1], 4), rowsum(m[2], 2));
    fill(m[1], 4, 100);
    fill(m[2] + 1, 2, -5);
    for (i = 0; i < 3; i++) { for (j = 0; j < 4; j++) printf("%d ", m[i][j]); printf("\n"); }
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) f[i][j] = i + j * 0.5;
    scale(f[1], 3, 4.0);
    for (i = 0; i < 2; i++) { for (j = 0; j < 3; j++) printf("%f ", f[i][j]); printf("\n"); }
    for (i = 0; i < 2; i++) for (j = 0; j < 2; j++) fill(c[i][j], 3, i * 6 + j * 3);
    printf("%d %d %d\n", cube_cell(c[1], 1, 2), cube_cell(c[0], 0, 1), rowsum(c[1][0], 3));
    printf("%d\n", *m[2] + m[1][3]);
    names[1][0] = 'o'; names[1][1] = 'k'; names[1][2] = 0;
    printf("%s\n", names[1]);
    return 0;
}
