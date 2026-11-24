int tbl[] = {10, 20, 30, 40};
char name[8] = "abc";
int main(void) {
    int p[5] = {1, 2};
    int q[] = {7, 8, 9};
    int r[2][3] = {{1}, {2, 3}};
    int z[3] = {0};
    char s[] = "hey";
    printf("%d %d %d\n", p[0], p[1], p[4]);
    printf("%d %d\n", sizeof(q), sizeof(q) / sizeof(q[0]));
    printf("%d %d %d\n", r[0][0], r[0][2], r[1][2]);
    printf("%d %d\n", z[0], z[2]);
    printf("%d %d %d\n", sizeof(tbl), sizeof(s), sizeof(r));
    printf("%d %d %d\n", tbl[3], name[2], name[5]);
    int i = 0, sum = 0;
    while (i < sizeof(tbl) / sizeof(int)) sum += tbl[i++];
    printf("%d\n", sum);
    return 0;
}
