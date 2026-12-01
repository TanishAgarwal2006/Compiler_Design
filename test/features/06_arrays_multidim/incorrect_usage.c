// Feature: multi-dimensional arrays, rejected programs: bad arguments, subscripts and assignment.
// Each marked line must give exactly the error named in its trailing comment.
int takes3(int a[][3]) { return a[0][0]; }
void takes_float(float a[]) { }

int main(void) {
    int m[2][4];
    int row[3];
    int f = takes3(m);                       // expect: cannot pass int[2][4] where int[][3]
    int x = 3;
    f = takes3(x);                           // expect: cannot pass int where int[][3]
    int mm[2][3];
    takes_float(mm[1]);                      // expect: cannot pass int[3] where float[] is expected
    f = row[1][1];                           // expect: subscripted value is not an array
    f = m[1];                                // expect: cannot assign a value of type int[4] to int
    return 0;
}
