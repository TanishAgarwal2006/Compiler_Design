// global variables with constant initializers, typedef, enum, const, sizeof,
// and name shadowing by blocks and locals (no function calls).
#include <stdio.h>

typedef int Number;
typedef float Real;
enum Mode { OFF, ON = 5, AUTO };

const int LIMIT = 10;
int x = 100;
Number total = LIMIT * 2 + 1;
Real half = 0.5;
char grade = 'B';
int size = sizeof(int) * 4 + sizeof(char);
int unset;

int main(void) {
    enum Mode m = AUTO;
    Number n = 4;
    Real r = n;
    const int k = 3;
    int y = k * 2;
    printf("%d %d %f %c %d %d\n", total, LIMIT, half, grade, size, unset);
    printf("%d\n", x);
    int x = 5;
    printf("%d\n", x);
    {
        int x = 7;
        x = x + 1;
        printf("%d\n", x);
        {
            int x = 9;
            printf("%d\n", x);
        }
        printf("%d\n", x);
    }
    printf("%d\n", x);
    printf("%d %d %d %d\n", OFF, ON, AUTO, m);
    printf("%d %f %d\n", n, r, y);
    total = total + 1;
    grade = grade + 1;
    unset = total;
    printf("%d %c %d\n", total, grade, unset);
    return 0;
}
