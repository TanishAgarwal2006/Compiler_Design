// Feature: simple lambdas (C++-style, compiled with g++ for the expected output).
// Typical use: no capture, by-value capture, several parameters, calling a function from a lambda,
// a lambda used inside a loop.
#include <stdio.h>

int scale = 3;                                        // globals are visible without capture
int twice(int x) { return x * 2; }

int main() {
    printf("[no capture]\n");
    auto square = [](int x) { return x * x; };
    auto add = [](int a, int b) { return a + b; };
    auto answer = []() { return 42; };
    printf("%d %d %d\n", square(7), add(3, 4), answer());
    printf("%d\n", add(square(3), square(4)));

    printf("[capture by value: the value at the moment of creation is kept]\n");
    int k = 10;
    auto plus_k = [k](int x) { return x + k; };
    k = 1000;
    printf("%d %d\n", plus_k(1), k);

    printf("[several captures and types]\n");
    int a = 2;
    float f = 1.5f;
    char c = 'A';
    auto mix = [a, f](int x) { return a * x + f; };
    auto next = [c]() { return c + 1; };
    printf("%f %d\n", mix(5), next());

    printf("[lambda that calls a function and a global]\n");
    auto both = [](int x) { return twice(x) + scale; };
    printf("%d\n", both(5));

    printf("[lambda inside a loop captures the current value]\n");
    int total = 0;
    for (int i = 1; i <= 4; i = i + 1) {
        int m = i * 10;
        auto step = [m, i](int x) { return m + i + x; };
        total = total + step(1);
    }
    printf("%d\n", total);
    return 0;
}
