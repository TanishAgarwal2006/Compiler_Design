// Feature: one-dimensional arrays, rejected programs: bad assignment and subscripts.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int n = 3;
    int h[3], k[3];
    h = k;                                   // expect: cannot assign to an array
    h += 1;                                  // expect: cannot assign to an array
    float idx = 1.0f;
    n = h[idx];                              // expect: array index must be an int or char
    n = n[1];                                // expect: subscripted value is not an array
    n = h[1][2];                             // expect: subscripted value is not an array
    return 0;
}
