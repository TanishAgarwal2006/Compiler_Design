// Feature: command-line input, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(int argc, char *argv[]) {
    int a = atoi(5);                         // expect: argument 1 of 'atoi'
    int b = atoi("1", "2");                  // expect: expects 1 argument
    int c = atoi();                          // expect: expects 1 argument
    return 0;
}
