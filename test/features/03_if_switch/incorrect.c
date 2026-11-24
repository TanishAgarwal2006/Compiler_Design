// Feature: if/else and switch, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 1, y = 2;
    float f = 1.0f;
    switch (x) {
        case 1: break;
        case 1: break;                       // expect: duplicate case value 1
        case y: break;                       // expect: case value must be a constant expression
        case 1.5: break;                     // expect: case value must be an integer constant
        default: break;
        default: break;                      // expect: duplicate 'default'
    }
    switch (f) { case 1: break; }            // expect: switch
    switch (x) { case 2: continue; }         // expect: 'continue' outside a loop
    break;                                   // expect: 'break' outside a loop or switch
    return 0;
}
