int g1[5] = {5, 4, 3};
int g2[2][3] = {{1, 2, 3}, {4, 5, 6}};
float gf[3] = {1.5, 2};
int main(void) {
    int a[6], i, j, k, s = 0;
    int m[3][4];
    int c[2][3][4];
    for (i = 0; i < 6; i++) a[i] = i * i;
    for (i = 0; i < 6; i++) s += a[i];
    printf("%d\n", s);
    for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) m[i][j] = i * 10 + j;
    m[2][3] += 100; m[1][1]++; --m[0][2];
    for (i = 0; i < 3; i++) { for (j = 0; j < 4; j++) printf("%d ", m[i][j]); printf("\n"); }
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) for (k = 0; k < 4; k++) c[i][j][k] = i * 100 + j * 10 + k;
    printf("%d %d %d\n", c[1][2][3], c[0][1][2], c[1][0][0]);
    printf("%d %d %d\n", g1[0], g1[2], g1[4]);
    printf("%d %d\n", g2[0][2], g2[1][0]);
    printf("%f %f %f\n", gf[0], gf[1], gf[2]);
    i = 2;
    a[i++] += 7; printf("%d %d\n", a[2], i);
    printf("%d %d\n", a[i--], i);
    printf("%d\n", a[a[1] + 1]);
    float f[3];
    f[0] = 1; f[1] = f[0] / 4; f[2] = a[3] + f[1];
    printf("%f %f %f\n", f[0], f[1], f[2]);
    int x = (a[1] = 9) + 1;
    printf("%d %d\n", x, a[1]);
    return 0;
}
