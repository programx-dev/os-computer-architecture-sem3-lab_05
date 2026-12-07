#include "command_io.h"
#include "contracts.h"
#include <stdio.h>
#include <stdlib.h>

void skip_line(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

int main(void) {
    int cmd;
    int res;
    printf("Commands: 1 - gcd, 2 - sort array\n");
    while ((res = scanf("%d", &cmd)) != EOF) {
        if (res != 1) {
            fprintf(stderr, "Input number of command.\n");
            skip_line();
            continue;
        }
        if (cmd == 1) {
            int a, b;
            if (scanf("%d %d", &a, &b) == 2 && a > 0 && b > 0) {
                printf("gcd(%d, %d) = %d\n", a, b, gcd(a, b));
            } else {
                fprintf(stderr, "Input 2 integers.\n");
                skip_line();
            }
        } else if (cmd == 2) {
            int n;
            if (scanf("%d", &n) != 1 || n <= 0) {
                fprintf(stderr, "Input size of array.\n");
                skip_line();
                continue;
            }

            int *arr = read_arr(n);
            if (arr == NULL) {
                skip_line();
                continue;
            }
            sort(arr, n);
            print_arr(arr, n);
            free(arr);
        } else {
            fprintf(stderr, "Unknown command.\n");
            skip_line();
        }
    }
    return 0;
}
