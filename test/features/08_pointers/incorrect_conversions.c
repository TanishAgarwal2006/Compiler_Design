// Feature: pointers, rejected programs: wrong types in initialisers, assignments, casts, arguments and results.
// Each marked line must give exactly the error named in its trailing comment.
void takes_int_ptr(int *p) { }
int *returns_float_ptr(void) { float f = 1.0f; return &f; }   // expect: cannot return a value of type float* from function

int main(void) {
    int x = 1, v = 5;
    float f = 2.0f;
    int arr[2];
    int *p = &x, *q = arr;
    int *fp = &f;                            // expect: cannot initialize 'fp' of type int* with a value of type float*
    p = v;                                   // expect: cannot assign a value of type int to int*
    p = &f;                                  // expect: cannot assign a value of type float* to int*
    int y = &x;                              // expect: cannot initialize 'y' of type int with a value of type int*
    y = *x;                                  // expect: cannot dereference a value of type int
    p = (int *)x;                            // expect: cannot cast int to int*
    float *fq = &f;
    takes_int_ptr(fq);                       // expect: cannot pass float* where int* is expected
    takes_int_ptr(2.5f);                     // expect: cannot pass
    return 0;
}
