// Feature: loops and goto, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
void other(void) { goto inner; }             // expect: goto to undefined label 'inner'

int main(void) {
    int a[3];
    float f = 1.5f;
    goto nowhere;                            // expect: goto to undefined label 'nowhere'
again:
    f = 2.0f;
again:                                       // expect: duplicate label 'again'
    f = 3.0f;
inner:
    for (; a;) { }                           // expect: condition of 'for' must be
    do { } while (a);                        // expect: condition of 'do-while' must be
    until (a) { }                            // expect: condition of 'until' must be
    return 0;
}

void stray(void) {
    continue;                                // expect: 'continue' outside a loop
    break;                                   // expect: 'break' outside a loop or switch
}
