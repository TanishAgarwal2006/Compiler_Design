// Feature: structures.
// Typical use: struct and typedef struct, members of several types, initialiser, copy by assignment,
// arrays of structs, struct with an array member, global and static structs.
#include <stdio.h>

struct Point { int x; int y; };
typedef struct { int id; float score; char tag[4]; } Item;

struct Point origin = {0, 0};                          // global struct with initialiser
Item stock[3];                                         // global array of structs

int dist2(int x1, int y1, int x2, int y2) {           // members are passed one by one
    int dx = x1 - x2, dy = y1 - y2;
    return dx * dx + dy * dy;
}

int next_id(void) {
    static struct Point counter;                       // static local struct
    counter.x = counter.x + 1;
    return counter.x;
}

int main(void) {
    printf("[members and initialiser]\n");
    struct Point p = {3, 4};
    printf("%d %d\n", p.x, p.y);
    p.x = p.x * 2;
    p.y += 1;
    printf("%d %d dist2=%d\n", p.x, p.y, dist2(p.x, p.y, origin.x, origin.y));

    printf("[copy by assignment is independent]\n");
    struct Point q;
    q = p;
    q.x = 100;
    printf("%d %d | %d %d\n", p.x, p.y, q.x, q.y);

    printf("[typedef struct with float and char array members]\n");
    Item it;
    it.id = 7; it.score = 2.5f;
    it.tag[0] = 'o'; it.tag[1] = 'k'; it.tag[2] = 0;
    printf("%d %f %s\n", it.id, it.score, it.tag);

    printf("[array of structs]\n");
    for (int i = 0; i < 3; i = i + 1) { stock[i].id = next_id(); stock[i].score = i * 1.5f; }
    float total = 0;
    for (int i = 0; i < 3; i = i + 1) total = total + stock[i].score;
    printf("%d %d %d total=%f\n", stock[0].id, stock[1].id, stock[2].id, total);
    stock[1] = stock[2];                               // element assignment
    printf("%d %f\n", stock[1].id, stock[1].score);
    return 0;
}
