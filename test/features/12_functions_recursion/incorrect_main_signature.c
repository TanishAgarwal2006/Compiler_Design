// Feature: functions, rejected program: main takes either no parameters or (int argc, char *argv[]).
int main(int a) {                            // expect: unsupported signature for 'main'
    return a;
}
