// Feature: arithmetic and bitwise operators, rejected programs: pointer operands to arithmetic.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int arr[2];
    int *p = arr;
    int *q = p * 2;                          // expect: invalid operands to '*' (int* and int)
    int *r = p + q;                          // expect: invalid operands to '+' (int* and int*)
    return 0;
}
