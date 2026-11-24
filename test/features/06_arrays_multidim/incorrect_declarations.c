// Feature: multi-dimensional arrays, rejected programs: bad dimensions and initialisers.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int a[3][];                              // expect: array size missing for dimension 2
    int b[2][2] = {{1, 2}, {3, 4}, {5, 6}};  // expect: too many initializers
    int c[2][2] = {{{1}, 2}, {3, 4}};        // expect: too many braces
    int d[2][2] = {{1, 2}, 3};               // expect: mixed nested and flat
    int e[2][2][2] = {{1, 2}, {3, 4}};       // expect: mixed nested and flat
    return 0;
}
