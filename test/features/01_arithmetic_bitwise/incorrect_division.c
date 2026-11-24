// Feature: arithmetic and bitwise operators, rejected programs: division and modulo by zero.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int zero_div = 1 / 0;                    // expect: division by zero
    int zero_mod = 5 % 0;                    // expect: division by zero
    int x = 4;
    x /= 0;                                  // expect: division by zero
    return 0;
}
