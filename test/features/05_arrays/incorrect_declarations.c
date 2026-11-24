// Feature: one-dimensional arrays, rejected programs: bad sizes and initialisers.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int n = 3;
    int a[];                                 // expect: array size missing in declaration of 'a'
    int b[0];                                // expect: must be a positive integer
    int c[n];                                // expect: array size of 'c' must be a constant expression
    void d[3];                               // expect: array 'd' of void
    int e[3] = {1, 2, 3, 4};                 // expect: too many initializers
    int f[3] = 5;                            // expect: needs a brace-enclosed initializer
    int g[2] = {"x", 1};                     // expect: cannot initialize element
    int br = {1, 2};                         // expect: braces around scalar initializer
    int two[2] = {{1}, {2}};                 // expect: too many braces in initializer of 'two'
    return 0;
}
