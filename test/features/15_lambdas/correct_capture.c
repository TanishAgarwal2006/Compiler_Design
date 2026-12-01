// Feature: simple lambdas, second program: captures in realistic use (g++ gives the expected output).
// Typical use: one captured value shared by several lambdas, lambdas created in a loop, float lambdas,
// a lambda that calls another lambda's result, and a lambda that calls a function.
#include <stdio.h>

int apply_twice(int x, int step) { return x + step + step; }

int main() {
    printf("[one captured value, several lambdas]\n");
    int base = 100;
    auto add_base = [base](int x) { return x + base; };
    auto sub_base = [base](int x) { return x - base; };
    printf("%d %d\n", add_base(5), sub_base(5));

    printf("[a lambda created in each loop turn keeps that turn's value]\n");
    for (int i = 1; i <= 3; i = i + 1) {
        auto times_i = [i](int x) { return x * i; };
        printf("%d ", times_i(10));
    }
    printf("\n");

    printf("[float parameters and captures]\n");
    float rate = 0.5f;
    auto scale = [rate](float x) { return x * rate; };
    auto average = [](float a, float b) { return (a + b) / 2.0f; };
    printf("%f %f\n", scale(9.0f), average(scale(4.0f), 5.0f));

    printf("[results of lambdas passed to other lambdas and to functions]\n");
    auto inc = [](int x) { return x + 1; };
    auto dbl = [](int x) { return x * 2; };
    printf("%d %d\n", dbl(inc(4)), inc(dbl(4)));
    int step = 3;
    auto walk = [step](int x) { return apply_twice(x, step); };
    printf("%d\n", walk(walk(1)));
    return 0;
}
