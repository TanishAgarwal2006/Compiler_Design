int g2[2][3] = {{1, 2, 3}, {4, 5, 6}};
int g3[2][2][2] = {{{1,2},{3,4}},{{5,6},{7,8}}};
char gs[] = "global";
int part[5] = {1, 2};
int sumrow(int r[], int n) { int i, s = 0; for (i = 0; i < n; i++) s += r[i]; return s; }
int main(void) {
    int i, j, k;
    int m[3][4];
    for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) m[i][j] = i * 10 + j;
    printf("%d %d %d\n", m[2][3], m[1][0], m[0][2]);
    printf("%d %d\n", g2[1][2], g3[1][0][1]);
    printf("%s %d\n", gs, sizeof(gs));
    for (i = 0; i < 5; i++) printf("%d ", part[i]);
    printf("\n");
    int cube[2][3][4]; int c = 0;
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) for (k = 0; k < 4; k++) cube[i][j][k] = c++;
    printf("%d %d\n", cube[1][2][3], cube[1][0][0]);
    printf("%d\n", sizeof(cube) / sizeof(int));
    printf("%d\n", sumrow(part, 5));
    char name[10] = "abc";
    name[3] = 'd'; name[4] = 0;
    printf("%s %d\n", name, name[7]);
    int idx = 1; int arr[4] = {5, 6, 7, 8};
    printf("%d %d\n", arr[idx + 1], arr[arr[0] - 4]);
    char cc[3] = {'x', 'y', 'z'}; cc[1] = cc[1] + 1; printf("%c%c%c\n", cc[0], cc[1], cc[2]);
    return 0;
}
