// Covers: common sub-expressions, repeated loads, loop-invariant code motion
int sum(int a[], int n, int x, int y) {
    int i, s = 0;
    for (i = 0; i < n; i++) {
        s += a[i] * (x * y) + (x * y);
    }
    return s;
}
int main(void) {
    int v[6] = {1, 2, 3, 4, 5, 6};
    int i, k = 0, p = 3, q = 5, r;
    for (i = 0; i < 6; i++) {
        r = v[i] + v[i];
        k += r * (p + q) - (p + q);
        v[i] = r;
    }
    printf("%d\n", k);
    printf("%d\n", sum(v, 6, 2, 3));
    int j = 0, m = 0;
    while (j < 4) {
        int t = v[2] + v[2];
        m += t * p;
        j++;
    }
    printf("%d %d\n", m, v[5] + v[5]);
    return 0;
}
