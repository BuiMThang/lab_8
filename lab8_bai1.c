#include <stdio.h>

void interchangeSort(int a[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[i] > a[j]) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
}

void selectionSort(int a[], int n) {
    int i, j, min, temp;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++)
            if (a[j] < a[min])
                min = j;
        if (min != i) {
            temp = a[i];
            a[i] = a[min];
            a[min] = temp;
        }
    }
}

void printArray(int a[], int n) {
    int i;
	for (i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main() {
    int A1[] = {5, 2, 9, 1, 5};
    int A2[] = {5, 2, 9, 1, 5};
    int n = 5;
	int i,j;
    printf("Interchange sort trace:\n");
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++) {
            if (A1[i] > A1[j]) {
                int t = A1[i]; A1[i] = A1[j]; A1[j] = t;
            }
            printf("i=%d, j=%d: ", i, j);
            printArray(A1, n);
        }

    printf("\nSelection sort trace:\n");
    for (i = 0; i < n - 1; i++) {
        int min = i;
        for (j = i + 1; j < n; j++)
            if (A2[j] < A2[min]) min = j;
        if (min != i) {
            int t = A2[i]; A2[i] = A2[min]; A2[min] = t;
        }
        printf("i=%d, min=%d: ", i, min);
        printArray(A2, n);
    }
    return 0;
}
