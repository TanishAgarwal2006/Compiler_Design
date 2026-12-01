int main(void) {
    int a, b, i, v[3];
    char c, d, w[16];
    float f;
    scanf("%d %d", &a, &b);
    scanf("%c", &c);
    scanf(" %c", &d);
    scanf("%f", &f);
    scanf("%s", w);
    for (i = 0; i < 3; i++) scanf("%d", &v[i]);
    printf("%d %d [%d] %c %f %s\n", a, b, c, d, f, w);
    printf("%d\n", v[0] + v[1] * v[2]);
    return 0;
}
