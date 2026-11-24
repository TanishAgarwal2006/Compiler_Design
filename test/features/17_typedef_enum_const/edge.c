// Feature: typedef, enum and const, edge cases.
// Typedef of a typedef, enum values that continue after an explicit value, negative enum values,
// enum constants in constant expressions, typedef name used as a parameter and result type,
// local typedef-typed arrays, const global array.
#include <stdio.h>

typedef int Number;
typedef Number Score;                                 // alias of an alias
typedef float Real;

enum Level { LOW = -2, MID, HIGH = 10, TOP };         // -2, -1, 10, 11
enum { A = 1 << 3, B = A + 2, C = B * 2 };            // constant expressions in an enum

const int primes[4] = {2, 3, 5, 7};

Score double_score(Score s) { return s * 2; }
Real half(Real r) { return r / 2; }

int main(void) {
    printf("[typedef of a typedef, as parameter and result]\n");
    Score s = 21;
    Number n = double_score(s);
    Real r = half(5);
    printf("%d %d %f\n", s, n, r);

    printf("[enum values continue counting]\n");
    printf("%d %d %d %d\n", LOW, MID, HIGH, TOP);
    printf("%d %d %d\n", A, B, C);
    enum Level lv = TOP;
    printf("%d %d\n", lv, lv - HIGH);
    int buf[B - A + 1];                               // enum constants in an array size
    buf[2] = 5;
    printf("%d\n", buf[2]);

    printf("[const global array]\n");
    int sum = 0;
    for (int i = 0; i < 4; i = i + 1) sum = sum + primes[i];
    printf("%d\n", sum);

    printf("[enum in comparison and arithmetic]\n");
    printf("%d %d\n", HIGH > MID, LOW + TOP);
    return 0;
}
