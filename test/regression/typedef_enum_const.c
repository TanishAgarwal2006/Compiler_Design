// typedef (scalar and array), enum constants, const used as an array size.
#include <stdio.h>

typedef int Count;
typedef char Letter;
typedef int Row[4];

enum Color { RED, GREEN = 5, BLUE };

const int SIZE = 3;

int main(void) {
    Count c = BLUE;
    Letter ch = 'A';
    Row r;
    int table[SIZE];
    int i;
    for (i = 0; i < 4; i++) r[i] = i * c;
    for (i = 0; i < SIZE; i++) table[i] = RED + GREEN + i;
    printf("%d %c %d %d\n", c, ch, r[3], table[2]);
    printf("%d\n", (int)sizeof(Row));
    return 0;
}
