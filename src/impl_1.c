#include "contracts.h"
#include <stdbool.h>

// Алгоритм Евклида
int gcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// Пузурьковая сортировка
void sort(int *arr, int n) {
    int i, j;
    int flag;
    for (i = 0; i < n; ++i) {
        flag = false;
        for (j = 0; j < n - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j + 1];
                arr[j + 1] = arr[j];
                arr[j] = t;
                flag = true;
            }
        }
        if (!flag) {
            break;
        }
    }
}
