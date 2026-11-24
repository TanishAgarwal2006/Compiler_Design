int main(void) {
    int a = 3, b = 8, m;
    m = a > b ? a : b;
    printf("%d\n", m);
    float f = a < b ? 1 : 2.5;
    printf("%f\n", f);
    char c = a ? 'y' : 'n';
    printf("%c\n", c);
    printf("%d\n", a ? b ? 1 : 2 : 3);
    printf("%s\n", a > 5 ? "big" : "small");
    a = 0;
    m = (a++ || b) ? a : -a;
    printf("%d %d\n", m, a);
    return 0;
}
