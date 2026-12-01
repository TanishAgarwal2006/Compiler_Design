// Feature: functions and recursion, second program: classic recursive algorithms.
// Typical use: single, double and mutual recursion, recursion on arrays and on digits.
#include <stdio.h>

int hanoi_moves(int disks) { return disks == 0 ? 0 : 2 * hanoi_moves(disks - 1) + 1; }
int ackermann(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ackermann(m - 1, 1);
    return ackermann(m - 1, ackermann(m, n - 1));
}
int digit_sum(int n) { return n < 10 ? n : n % 10 + digit_sum(n / 10); }
int reverse_digits(int n, int acc) { return n == 0 ? acc : reverse_digits(n / 10, acc * 10 + n % 10); }
int binary_search(int a[], int lo, int hi, int key) {
    if (lo > hi) return -1;
    int mid = (lo + hi) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? binary_search(a, mid + 1, hi, key) : binary_search(a, lo, mid - 1, key);
}
int sum_array(int a[], int n) { return n == 0 ? 0 : a[n - 1] + sum_array(a, n - 1); }
int collatz_steps(int n) { return n == 1 ? 0 : 1 + collatz_steps(n % 2 == 0 ? n / 2 : 3 * n + 1); }
int is_palindrome(char s[], int lo, int hi) {
    if (lo >= hi) return 1;
    return s[lo] == s[hi] && is_palindrome(s, lo + 1, hi - 1);
}

int main(void) {
    printf("[tower of hanoi and ackermann]\n");
    printf("%d %d %d\n", hanoi_moves(1), hanoi_moves(5), hanoi_moves(10));
    printf("%d %d\n", ackermann(2, 3), ackermann(3, 3));

    printf("[recursion on digits]\n");
    printf("%d %d %d\n", digit_sum(0), digit_sum(98765), reverse_digits(12345, 0));

    printf("[recursion on arrays]\n");
    int sorted[8] = {2, 3, 5, 7, 11, 13, 17, 19};
    printf("%d %d %d\n", binary_search(sorted, 0, 7, 11), binary_search(sorted, 0, 7, 2), binary_search(sorted, 0, 7, 4));
    printf("%d\n", sum_array(sorted, 8));

    printf("[collatz and palindromes]\n");
    printf("%d %d\n", collatz_steps(1), collatz_steps(27));
    char word[6] = "level";
    char other[6] = "levee";
    printf("%d %d\n", is_palindrome(word, 0, 4), is_palindrome(other, 0, 4));
    return 0;
}
