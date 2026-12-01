// global variables with constant initializers, global arrays, constant folding.
#include <stdio.h>

#define N 4
int base = 10 + 5 * 2;
float ratio = 2.5;
char letter = 'Z';
int table[4] = {1, 2, 3, 4};
int grid[2][2] = {{1, 2}, {3, 4}};
char name[] = "global";
int size = sizeof(int) * 4;

int main(void) {
    printf("%d %f %c %d %d %s %d\n", base, ratio, letter, table[3], grid[1][0], name, size);
    return 0;
}
