// Feature: pointers, rejected programs: operations that are not allowed on pointers.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 1, v = 5;
    float f = 2.0f;
    int arr[2];
    int *p = &x, *q = arr;
    int y = 0;
    q = &(x + v);                            // expect: cannot take the address of this expression
    q = &arr;                                // expect: cannot take the address of this expression
    &x = 0;                                  // expect: cannot assign to this expression
    p = p + q;                               // expect: invalid operands to '+' (int* and int*)
    y = p * 2;                               // expect: invalid operands to '*' (int* and int)
    float *fq = &f;
    y = p - fq;                              // expect: invalid operands to '-' (int* and float*)
    y = p[1.5f];                             // expect: array index must be an int or char
    void *vp = 0;
    vp = vp + 1;                             // expect: arithmetic on a void*
    return 0;
}
