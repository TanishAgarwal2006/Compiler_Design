// float arithmetic, int/float mixing, casts, comparisons, double as float.
#include <stdio.h>

float half(int x) {
    return x / 2.0;
}

int main(void) {
    float f = 1.5;
    int i = 3;
    double d = 2;
    float r = f * i + d;
    int t = (int)r;
    char c = (char)(i + 62);
    printf("%f %d %c %f\n", r, t, c, half(7));
    if (f < i && r > 5) printf("ok\n");
    i = f + 0.7;
    printf("%d\n", i);
    return 0;
}
