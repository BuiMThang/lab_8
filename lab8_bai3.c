#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char id[10];
    char name[31];
    float gpa;
} Student;

void selection_sort(Student a[], int n, long *cmp, long *swp) {
    *cmp = *swp = 0;
    int i,j;
	for (i = 0; i < n - 1; ++i) {
        int minPos = i;
        for (j = i + 1; j < n; ++j) {
            (*cmp)++;
            if (a[j].gpa < a[minPos].gpa ||
                (a[j].gpa == a[minPos].gpa && strcmp(a[j].id, a[minPos].id) < 0))
                minPos = j;
        }
        if (minPos != i) {
            Student t = a[i];
            a[i] = a[minPos];
            a[minPos] = t;
            (*swp)++;
        }
    }
}

void stable_selection_sort(Student a[], int n, long *cmp, long *mov) {
    *cmp = *mov = 0;
    int i,j,k;
	for (i = 0; i < n - 1; ++i) {
        int minPos = i;
        for (j = i + 1; j < n; ++j) {
            (*cmp)++;
            if (a[j].gpa < a[minPos].gpa ||
                (a[j].gpa == a[minPos].gpa && strcmp(a[j].id, a[minPos].id) < 0))
                minPos = j;
        }
        Student key = a[minPos]; (*mov)++;
        for (k = minPos; k > i; --k) { a[k] = a[k - 1]; (*mov)++; }
        a[i] = key; (*mov)++;
    }
}

void print(Student a[], int n) {
    int i;
	for (i = 0; i < n; i++)
        printf("%-5s %-10s %.2f\n", a[i].id, a[i].name, a[i].gpa);
}

int main() {
    Student a[] = {
        {"A01","Nam",3.2},{"A02","Binh",3.5},{"A03","An",3.2},
        {"A04","Linh",3.8},{"A05","Hoa",3.2}
    };
    int n = sizeof(a)/sizeof(a[0]);
    Student b[100]; memcpy(b,a,sizeof(a));

    long cmp, swp, mov;
    selection_sort(a, n, &cmp, &swp);
    printf("Selection sort (thuong): cmp=%ld swp=%ld\n", cmp, swp);
    print(a, n);

    stable_selection_sort(b, n, &cmp, &mov);
    printf("\nStable Selection sort: cmp=%ld mov=%ld\n", cmp, mov);
    print(b, n);
    return 0;
}
