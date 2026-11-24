int main(void) {
    float a = 0.1f, b = 0.2f, c = a + b;
    printf("%f %d\n", c, c == 0.3f);
    float neg = -3.75f;
    printf("%f %d %d\n", neg, (int) neg, (int)(neg * -1));
    if (a) printf("nonzero\n");
    float z = 0.0f;
    if (!z) printf("zero\n");
    int i; float s = 0;
    for (i = 1; i <= 4; i++) s += 1.0f / i;
    printf("%f\n", s);
    float f = 7; int k = 2;
    printf("%f %f\n", f / k, k / 4.0f);
    printf("%d\n", 7 / 2 * 2.0 > 6.5);
    int t = 3.99f; printf("%d\n", t);
    float big = 16777216.0f; big = big + 1; printf("%f\n", big);
    float r = (float) 1 / 3; printf("%f\n", r);
    return 0;
}
