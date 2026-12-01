// Feature: structures, rejected programs: members, assignment and subscripts.
// Each marked line must give exactly the error named in its trailing comment.
struct A { int x; };
struct B { int x; };
int main(void) {
    struct A a;
    struct B b;
    struct A arr[2];
    struct Unknown u;                        // expect: unknown struct 'Unknown'
    int n = 3;
    a = b;                                   // expect: cannot assign a value of type struct B to struct A
    a.nothing = 1;                           // expect: has no member 'nothing'
    n = n.x;                                 // expect: needs a struct variable
    arr.x = 1;                               // expect: needs 1 subscript(s)
    n = a + 1;                               // expect: needs an int, char or float operand (got struct A)
    struct A twice;
    struct A twice;                          // expect: redeclaration of 'twice'
    struct A init = {1, 2};                  // expect: a struct takes one brace list with at most 1 value(s)
    arr[n++] = a;                            // expect: side-effect-free subscripts
    return 0;
}
