// printf and scanf with %d %c %f %s %%.
#include <stdio.h>

int main(void) {
    int n;
    char c;
    float f;
    char word[20];
    int nums[3];
    int i;
    scanf("%d", &n);
    scanf(" %c", &c);
    scanf("%f", &f);
    scanf("%s", word);
    for (i = 0; i < 3; i++) scanf("%d", &nums[i]);
    printf("n=%d c=%c f=%f word=%s 100%%\n", n, c, f, word);
    printf("%d %d %d\n", nums[0], nums[1], nums[2]);
    return 0;
}
