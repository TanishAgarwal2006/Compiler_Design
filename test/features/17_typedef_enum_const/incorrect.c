// Feature: typedef, enum and const, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
enum E { P, Q, P };                          // expect: redeclaration of 'P'
enum F { ONE };
int takes_enum(enum F) { return 0; }         // expect: parameter name omitted

int main(void) {
    enum Missing m;                          // expect: unknown enum 'Missing'
    const int k = 1;
    k = 2;                                   // expect: read-only variable 'k'
    k++;                                     // expect: read-only variable 'k'
    ONE = 3;                                 // expect: cannot assign to this expression
    return 0;
}
