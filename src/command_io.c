#include "command_io.h"
#include <stdio.h>
#include <stdlib.h>

int *read_arr(int n) {
    int *arr = calloc(n, sizeof(int));
    if (arr == NULL) {
        perror("calloc");
        return NULL;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "Expected %d integers.\n", n);
            free(arr);
            return NULL;
        }
    }
    return arr;
}

void print_arr(const int *arr, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
