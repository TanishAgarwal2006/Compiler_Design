#include <stdio.h>

int apply_all(int n) {
    int k = n;
    auto addk = [k](int x) { return x + k; };
    k = 0;                      // the lambda keeps the value k had when it was defined
    return addk(100) + k;
}

int main() {
    int a = 10, b = 5;
    float f = 1.5;
    char c = 'A';
    auto sum = [a, b](int x) { return a + b + x; };
    auto fl = [f](float x) { return x * f; };
    auto next = [c]() { return c + 1; };
    auto mix = [a, f](int x) { return a * x + f; };
    a = 1000; b = 2000; f = 9.0; c = 'Z';
    printf("%d %d\n", sum(1), sum(2));
    printf("%f\n", fl(2.0));
    printf("%d %c\n", next(), next());
    printf("%f\n", mix(3));
    printf("%d %d\n", apply_all(7), apply_all(8));
    int i, acc = 0;
    for (i = 0; i < 4; i++) {
        int m = i * 10;
        auto inloop = [m, i](int x) { return m + i + x; };
        acc += inloop(1);
    }
    printf("%d\n", acc);
    return 0;
}
