// Feature: unsupported, rejected programs: lambda forms beyond a simple by-value lambda.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 1;
    auto by_ref = [&x](int y) { return x + y; };   // expect: unsupported feature: lambda capture by reference
    return by_ref(2);
}
