// Feature: arithmetic and bitwise operators, rejected programs: float operands to integer-only operators.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    float f = 1.5f;
    float g = f % 2;                         // expect: operator '%' needs int or char operands
    int h = f & 1;                           // expect: operator '&' needs int or char operands
    int k = f << 1;                          // expect: operator '<<' needs int or char operands
    int n = ~f;                              // expect: operator '~' needs an int or char operand
    f %= 2;                                  // expect: needs int or char operands
    f <<= 1;                                 // expect: needs int or char operands
    return 0;
}
