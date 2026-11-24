// Feature: unsupported, rejected programs: struct forms the compiler does not handle.
// Each marked line must give exactly the error named in its trailing comment.
union U { int i; float f; };                 // expect: unsupported feature: union

struct A { int x; };
struct B { struct A inner; };                // expect: unsupported feature: nested structs

int by_value(struct A a) { return a.x; }     // expect: unsupported feature: struct parameters

struct A by_result(void) {                   // expect: unsupported feature: functions returning a struct
    struct A a;
    a.x = 1;
    return a;
}

int main(void) {
    struct A a;
    struct A *pa;                            // expect: unsupported feature: pointers to arrays or structs
    int *p = &a;                             // expect: unsupported feature: address of a struct
    return 0;
}
