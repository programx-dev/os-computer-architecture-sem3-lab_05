#include "contracts.h"
#include <stdio.h>

void print(int *arr, int n) {
    int i = 0;
    for (i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int gcd(int a, int b) {
    if (a == b) {
        return a;
    }
    if (a == 0) {
        return b;
    }
    if (b == 0) {
        return a;
    }
    int i;
    int mx = 1;
    for (i = 1; i <= a && i <= b; ++i) {
        if (a % i == 0 && b % i == 0) {
            mx = i;
        }
    }
    return mx;
}

// Быстрая сортировка
// [l..i)[i+1..?..j-1](j.r]
int partition(int *arr, int l, int r) {
    int pivot = arr[l + (r - l) / 2];
    int i = l - 1;
    int j = r + 1;
    while (1) {
        do {
            ++i;
        } while (arr[i] < pivot);
        do {
            --j;
        } while (pivot < arr[j]);
        if (i >= j) {
            return j;
        }
        int t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }
}

// [l...r]
void quick_sort(int *arr, int l, int r) {
    if (l >= r) {
        return;
    }
    int p = partition(arr, l, r);
    quick_sort(arr, l, p);
    quick_sort(arr, p + 1, r);
}

void sort(int *arr, int n) {
    quick_sort(arr, 0, n - 1);
}
