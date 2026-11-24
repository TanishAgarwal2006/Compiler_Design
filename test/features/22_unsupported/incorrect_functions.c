// Feature: unsupported, rejected programs: function forms the compiler does not handle.
// Each marked line must give exactly the error named in its trailing comment.
int variadic(int first, ...) {               // expect: unsupported feature: variadic functions
    return first;
}

int add(int a, int b) { return a + b; }

int main(void) {
    int (*op)(int, int);                     // expect: unsupported feature: function pointers
    int table[2];
    table[0](1);                             // expect: only direct calls
    return add(1, 2);
}
