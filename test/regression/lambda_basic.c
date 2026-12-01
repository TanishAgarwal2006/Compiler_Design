#include <stdio.h>

int scale = 3;

int twice_global(int x) { return x * 2; }

void shout(int n) { printf("n=%d\n", n); }

int main() {
    auto sq = [](int x) { return x * x; };
    auto add = [](int a, int b) { return a + b; };
    auto half = [](float x) { return x / 2; };
    auto uses_global = [](int x) { return twice_global(x) + scale; };
    auto say = [](int n) { shout(n + 1); };
    auto zero = []() { return 42; };
    auto isbig = [](int x) { return x > 10; };
    int i, total = 0;
    for (i = 1; i <= 5; i++) {
        total += sq(i);
    }
    printf("%d %d %d\n", total, add(3, 4), add(sq(3), sq(4)));
    printf("%f %d %d\n", half(7.0), uses_global(5), zero());
    say(9);
    printf("%d %d\n", isbig(11), isbig(3));
    {
        auto sq = [](int x) { return x + 1000; };   // shadows the outer lambda
        printf("%d\n", sq(1));
    }
    printf("%d\n", sq(2));
    return 0;
}
