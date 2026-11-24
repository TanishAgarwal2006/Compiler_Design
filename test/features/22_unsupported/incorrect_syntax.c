// Feature: unsupported, rejected programs: syntax the grammar does not accept at all.
// Each marked line must give a syntax error containing the text in its comment.
int main(void) {
    int x = 1;
    int &r = x;                              // expect: unexpected token '&'
    int a[3];
    int (*pa)[3] = &a;                       // expect: unexpected token '['
    return 0;
}

template <typename T> T id(T v) { return v; }   // expect: unexpected token 'template'
