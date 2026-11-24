// Feature: scope and static, edge cases.
// Same name in different functions, a parameter shadowing a global, for-loop variable scope,
// recursion with a static counter, separate static variables in two functions, initialisation order,
// global initialised from a constant expression, variable declared in a nested block after use elsewhere.
#include <stdio.h>

int g = 10;
int derived = 2 * 8 + 1;                              // constant expression initialiser
int zero;                                             // globals start at 0

int shadow_param(int g) { g = g + 1; return g; }      // parameter hides the global
int use_global(void) { return g; }

int calls_a(void) { static int n; n = n + 1; return n; }       // two statics named n
int calls_b(void) { static int n = 100; n = n + 1; return n; }

int recursive_calls(int depth) {
    static int count = 0;                             // shared by every recursive activation
    count = count + 1;
    if (depth > 0) recursive_calls(depth - 1);
    return count;
}

int main(void) {
    printf("[parameter shadows a global]\n");
    printf("%d %d %d\n", shadow_param(5), use_global(), g);

    printf("[constant-expression and default initial values]\n");
    printf("%d %d\n", derived, zero);

    printf("[two statics with the same name are independent]\n");
    calls_a(); calls_a(); calls_b();
    printf("%d %d\n", calls_a(), calls_b());

    printf("[static counter shared by recursion]\n");
    printf("%d\n", recursive_calls(4));

    printf("[loop variable ends with the loop]\n");
    int i = 50;
    for (int i = 0; i < 3; i = i + 1) { }
    printf("%d\n", i);
    for (int k = 0; k < 2; k = k + 1) { int tmp = k * 10; printf("%d ", tmp); }
    for (int k = 5; k < 7; k = k + 1) { int tmp = k * 10; printf("%d ", tmp); }
    printf("\n");

    printf("[inner declaration after an outer one]\n");
    int a = 1;
    { int b = a + 10; int a = b * 2; printf("%d %d\n", a, b); }
    printf("%d\n", a);
    return 0;
}
