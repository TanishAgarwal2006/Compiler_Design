// Covers: sqrtf, sqrt, fabsf, fabs on floats and on int arguments (converted to float).
#include <stdio.h>
#include <math.h>

int main(void) {
    float a = 2.25;
    float b = -3.5;
    printf("%f\n", sqrtf(a));
    printf("%f\n", fabsf(b));
    printf("%f\n", sqrt(16.0));
    printf("%f\n", fabs(-0.125));
    printf("%f\n", sqrtf(a) + fabsf(b) * 2.0);
    printf("%f\n", sqrt(81));
    return 0;
}
