#include "command_io.h"
#include "contracts.h"
#include <dlfcn.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void skip_line(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

void *load_impl(int impl_num, GCD **gcd_fn, SORT **sort_fn) {
    void *handle;
    const char *path = impl_num == 1 ? "./libimpl1.so" : "./libimpl2.so";

    handle = dlopen(path, RTLD_NOW);
    if (handle == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        return NULL;
    }

    void *addr_gcd = dlsym(handle, "gcd");
    if (addr_gcd == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        dlclose(handle);
        return NULL;
    }

    void *addr_sort = dlsym(handle, "sort");
    if (addr_sort == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        dlclose(handle);
        return NULL;
    }

    *gcd_fn = (GCD *)addr_gcd;
    *sort_fn = (SORT *)addr_sort;

    return handle;
}

int main(void) {
    int cmd;
    int res;
    int impl_num = 1;
    GCD *gcd_fn = NULL;
    SORT *sort_fn = NULL;
    void *handle = load_impl(impl_num, &gcd_fn, &sort_fn);

    if (handle == NULL) {
        return EXIT_FAILURE;
    }

    printf("Commands: 0 - switch implementation, 1 - gcd, 2 - sort array\n");
    while ((res = scanf("%d", &cmd)) != EOF) {
        if (res != 1) {
            fprintf(stderr, "Input number of command.\n");
            skip_line();
            continue;
        }
        if (cmd == 0) {
            impl_num = 1 + impl_num % 2;
            void *handle_tmp = load_impl(impl_num, &gcd_fn, &sort_fn);
            if (handle_tmp == NULL) {
                dlclose(handle);
                return EXIT_FAILURE;
            }
            if (dlclose(handle) != 0) {
                fprintf(stderr, "%s\n", dlerror());
                dlclose(handle_tmp);
                return EXIT_FAILURE;
            };
            handle = handle_tmp;
            printf("Switched to implementation %d\n", impl_num);
        } else if (cmd == 1) {
            int a, b;
            if (scanf("%d %d", &a, &b) == 2 && a > 0 && b > 0) {
                printf("gcd(%d, %d) = %d\n", a, b, gcd_fn(a, b));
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
            sort_fn(arr, n);
            print_arr(arr, n);
            free(arr);
        } else {
            fprintf(stderr, "Unknown command.\n");
            skip_line();
        }
    }

    dlclose(handle);

    return EXIT_SUCCESS;
}
