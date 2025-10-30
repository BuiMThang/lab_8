#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void interchange_sort(int a[], int n, long *cmp, long *swp) {
    *cmp = *swp = 0;
    int i,j;
	for (i = 0; i < n - 1; ++i)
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

void selection_sort(int a[], int n, long *cmp, long *swp) {
    *cmp = *swp = 0;
    int i,j;
    for (i = 0; i < n - 1; ++i) {
        int minPos = i;
        for (j = i + 1; j < n; ++j) {
            (*cmp)++;
            if (a[j] < a[minPos]) minPos = j;
        }
        if (minPos != i) {
            int t = a[i];
            a[i] = a[minPos];
            a[minPos] = t;
            (*swp)++;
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

double ms(clock_t t0, clock_t t1) {
    return 1000.0 * (t1 - t0) / CLOCKS_PER_SEC;
}

int main() {
    srand(time(NULL));
    int sizes[] = {500, 5000, 50000};
    char *types[] = {"Tang dan", "Giam dan", "Ngau nhien"};
    void (*gens[])(int*, int) = {gen_increasing, gen_decreasing, gen_random};
	int t,s,i;
    for (t = 0; t < 3; t++) {
        for (s = 0; s < 3; s++) {
            int n = sizes[s];
            int *a = (int*)malloc(n * sizeof(int));
            int *b = (int*)malloc(n * sizeof(int));
            gens[t](a, n);
            for (i = 0; i < n; i++) b[i] = a[i];

            long cmp, swp;
            clock_t t0 = clock();
            interchange_sort(a, n, &cmp, &swp);
            clock_t t1 = clock();
            printf("Interchange  | %-10s n=%5d cmp=%10ld swp=%10ld time=%.2f ms\n",
                   types[t], n, cmp, swp, ms(t0, t1));

            clock_t t2 = clock();
            selection_sort(b, n, &cmp, &swp);
            clock_t t3 = clock();
            printf("Selection    | %-10s n=%5d cmp=%10ld swp=%10ld time=%.2f ms\n\n",
                   types[t], n, cmp, swp, ms(t2, t3));

            free(a);
            free(b);
        }
    }
    return 0;
}
