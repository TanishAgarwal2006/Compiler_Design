// Feature: unsupported, rejected programs: C++ classes and new/delete.
// Each marked line must give exactly the error named in its trailing comment.
class Shape {                                // expect: unsupported feature: classes
public:
    int sides;
};

int main(void) {
    int *p = new int;                        // expect: unsupported feature: new
    delete p;                                // expect: unsupported feature: delete
    return 0;
}
