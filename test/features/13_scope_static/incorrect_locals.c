// Feature: scope and static, rejected programs: bad locals, scopes and const.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int a = 1;
    int a = 2;                               // expect: redeclaration of 'a'
    {
        int inner = 3;
    }
    a = inner;                               // expect: use of undeclared identifier 'inner'
    a = missing;                             // expect: use of undeclared identifier 'missing'
    const int c = 1;
    c = 2;                                   // expect: read-only variable 'c'
    return 0;
}
