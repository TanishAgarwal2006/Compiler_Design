// Feature: structures, edge cases.
// Single-member struct, struct containing arrays, array of structs of arrays, assignment copies arrays,
// two struct types with the same member names, struct sizeof with padding, shadowing a member name.
#include <stdio.h>

struct One { int v; };
struct Box { int cells[3]; int n; };
struct A { int x; };
struct B { int x; };
struct Mixed { char c; int i; char d; };

int main(void) {
    printf("[single-member struct]\n");
    struct One o = {5};
    o.v++;
    printf("%d\n", o.v);

    printf("[array member and copy of the whole array]\n");
    struct Box b1 = {{1, 2, 3}, 3};
    struct Box b2;
    b2 = b1;
    b2.cells[0] = 99;
    b2.n = b2.n + 1;
    printf("%d %d %d | %d %d\n", b1.cells[0], b1.cells[2], b1.n, b2.cells[0], b2.n);

    printf("[array of structs with array members]\n");
    struct Box boxes[2];
    for (int i = 0; i < 2; i = i + 1) {
        boxes[i].n = i + 1;
        for (int j = 0; j < 3; j = j + 1) boxes[i].cells[j] = i * 10 + j;
    }
    printf("%d %d %d\n", boxes[0].cells[2], boxes[1].cells[0], boxes[1].n);

    printf("[same member names in different structs]\n");
    struct A a; struct B b;
    a.x = 1; b.x = 2;
    printf("%d %d\n", a.x, b.x);

    printf("[member of a struct element selected by an expression]\n");
    struct One list[3];
    list[0].v = 10; list[1].v = 20; list[2].v = 30;
    int k = 1;
    list[k + 1].v = list[k].v + list[0].v;
    printf("%d %d %d\n", list[0].v, list[1].v, list[2].v);

    printf("[local struct shadows a global name]\n");
    int x = 7;
    struct One x2;
    x2.v = x;
    printf("%d\n", x2.v);

    printf("[struct sizes follow C alignment]\n");
    printf("%d %d %d\n", sizeof(struct One), sizeof(struct Box), sizeof(struct Mixed));
    return 0;
}
