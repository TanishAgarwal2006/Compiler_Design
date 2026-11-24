float avg(int a[], int n) {
    int i, s = 0;
    for (i = 0; i < n; i++) s += a[i];
    return (float) s / n;
}
void fill(int a[], int n, int v) { int i; for (i = 0; i < n; i++) a[i] = v + i; }
int trace(int m[][3], int n) {
    int i, t = 0;
    for (i = 0; i < n; i++) t += m[i][i];
    m[0][0] = -1;
    return t;
}
int length(char s[]) { int n = 0; while (s[n]) n++; return n; }
void upper(char s[]) { int i; for (i = 0; s[i]; i++) if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32; }
float scale(float x, int k) { return x * k; }
char next(char c) { return c + 1; }
int add(int a, int b) { return a + b; }
void hello(void) { printf("hello\n"); }
int sq(int x) { return x * x; }
int g = 5;
int bump(void) { g++; return g; }
int main(void) {
    int a[5], m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    char s[] = "mixed Case";
    fill(a, 5, 10);
    printf("%d %d %f\n", a[0], a[4], avg(a, 5));
    printf("%d ", trace(m, 3));
    printf("%d\n", m[0][0]);
    printf("%d %s ", length(s), s);
    upper(s);
    printf("%s %d\n", s, length("lit"));
    printf("%f %c %d\n", scale(2, 3), next('a'), add('a', 2.9));
    hello();
    printf("%d\n", add(sq(add(1, 2)), sq(2)));
    printf("%d\n", bump());
    printf("%d\n", bump());
    float f = scale(1.5, 2) + add(1, 1);
    printf("%f\n", f);
    return 0;
}
