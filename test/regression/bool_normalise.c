// Covers: bool is normalised to 0/1 on initialisation, assignment, return and argument passing.
#include <stdio.h>

bool nonzero(int x) { return x; }
bool is_big(float f) { return f; }
int twice(bool b) { return b + b; }
bool g = 7;

int main(void) {
    bool a = 5, b = 0, c = -3, d = 0.5;
    int n = 9;
    printf("%d %d %d %d\n", a, b, c, d);
    b = n;
    a = 0;
    printf("%d %d\n", a, b);
    printf("%d %d\n", nonzero(42), nonzero(0));
    printf("%d %d\n", is_big(2.5), is_big(0.0));
    printf("%d %d\n", twice(100), g);
    bool arr[3] = {2, 0, 9};
    printf("%d %d %d\n", arr[0], arr[1], arr[2]);
    printf("%d\n", a + b + c);
    return 0;
}
