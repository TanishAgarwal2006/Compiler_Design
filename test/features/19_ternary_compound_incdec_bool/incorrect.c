// Feature: ternary, compound assignment, ++/--, bool: rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
void nothing(void) {}

int main(void) {
    int x = 4, y;
    float f = 1.0f;
    int arr[2];
    int *p = &x;
    int *q = &y;
    y = x > 0 ? p : x;                       // expect: incompatible
    x /= 0;                                  // expect: division by zero
    f %= 2;                                  // expect: needs int or char operands
    p *= 2;                                  // expect: needs '+=' or '-='
    arr += 1;                                // expect: cannot assign to an array
    (x + 1)++;                               // expect: cannot apply '++'
    5++;                                     // expect: cannot apply '++'
    x += nothing();                          // expect: void
    return 0;
}
