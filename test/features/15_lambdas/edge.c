// Feature: simple lambdas, edge cases (compiled with g++ for the expected output).
// Shadowing a lambda name in an inner block, a lambda with a void body, a lambda calling another
// lambda's result, capturing a parameter, float parameters, comparison result, same body twice.
#include <stdio.h>

void shout(int n) { printf("n=%d\n", n); }

int offset_by(int base) {
    auto f = [base](int x) { return x + base; };      // captures a parameter
    base = 0;
    return f(100) + base;
}

int main() {
    printf("[shadowing a lambda in an inner block]\n");
    auto f = [](int x) { return x + 1; };
    {
        auto f = [](int x) { return x + 1000; };
        printf("%d\n", f(1));
    }
    printf("%d\n", f(1));

    printf("[void lambda and boolean result]\n");
    auto say = [](int n) { shout(n + 1); };
    auto is_big = [](int x) { return x > 10; };
    say(9);
    printf("%d %d\n", is_big(11), is_big(3));

    printf("[captured parameter]\n");
    printf("%d %d\n", offset_by(7), offset_by(8));

    printf("[float parameters and results]\n");
    auto half = [](float x) { return x / 2; };
    auto lerp = [](float a, float b, float t) { return a + (b - a) * t; };
    printf("%f %f\n", half(7.0f), lerp(0.0f, 10.0f, 0.25f));

    printf("[results of one lambda feed another]\n");
    auto inc = [](int x) { return x + 1; };
    auto dbl = [](int x) { return x * 2; };
    printf("%d\n", dbl(inc(dbl(inc(1)))));

    printf("[two lambdas with the same captured name]\n");
    int n = 5;
    auto first = [n](int x) { return x + n; };
    n = 50;
    auto second = [n](int x) { return x + n; };
    printf("%d %d\n", first(1), second(1));
    return 0;
}
