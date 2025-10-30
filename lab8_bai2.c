#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void interchange_sort(int a[], int n, long *cmp, long *swp) {
    *cmp = *swp = 0;
    int i,j;
	for (i = 0; i < n - 1; ++i) {
        for (j = i + 1; j < n; ++j) {
            (*cmp)++;
            if (a[i] > a[j]) {
                int t = a[i];
                a[i] = a[j];
                a[j] = t;
                (*swp)++;
            }
        }
    }
}

void gen_increasing(int a[], int n) {
    int i;
	for (i = 0; i < n; i++) a[i] = i;
}

void gen_decreasing(int a[], int n) {
    int i;
	for (i = 0; i < n; i++) a[i] = n - i;
}

void gen_random(int a[], int n) {
    int i;
	for (i = 0; i < n; i++) a[i] = rand() % n;
}

void gen_near_sorted(int a[], int n) {
    int i,k;
	for (i = 0; i < n; i++) a[i] = i;
    int swaps = n * 0.05;
    for (k = 0; k < swaps; k++) {
        int i = rand() % n;
        int j = rand() % n;
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}

double ms(clock_t t0, clock_t t1) {
    return 1000.0 * (t1 - t0) / CLOCKS_PER_SEC;
}

int main() {
    srand(time(NULL));
    int sizes[] = {100, 1000, 10000};
    int nType = 4;
    char *typeName[] = {"Tang dan", "Giam dan", "Ngau nhien", "Gan co thu tu"};
    void (*gens[])(int*, int) = {gen_increasing, gen_decreasing, gen_random, gen_near_sorted};
	int t,s;
    for (t = 0; t < nType; t++) {
        for (s = 0; s < 3; s++) {
            int n = sizes[s];
            int *a = (int*)malloc(n * sizeof(int));
            gens[t](a, n);
            long cmp, swp;
            clock_t t0 = clock();
            interchange_sort(a, n, &cmp, &swp);
            clock_t t1 = clock();
            printf("%-15s n=%5d  cmp=%10ld  swp=%10ld  time=%.2f ms\n",
                   typeName[t], n, cmp, swp, ms(t0, t1));
            free(a);
        }
    }
    return 0;
}
