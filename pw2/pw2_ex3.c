#include <stdio.h>

int read_array(double *a, int max_elem, int *nb_elem) {
    int i = 0;
    printf("Enter floating-point numbers (non-number or EOF to stop):\n");

    // read values until we hit max or invalid input
    while (i < max_elem && scanf("%lf", &a[i]) == 1) {
        i++;
    }

    *nb_elem = i;
    if (i == 0) return -1;  // nothing was read
    return 0;
}

void sort_array(double *a, int nb_elem) {
    // simple bubble sort
    for (int i = 0; i < nb_elem - 1; i++) {
        for (int j = 0; j < nb_elem - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                double temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void display_array(double *a, int nb_elem) {
    // print all sorted values
    printf("\nSorted values:\n");
    for (int i = 0; i < nb_elem; i++) {
        printf("%.3f ", a[i]);
    }
    printf("\n");
}

int main(void) {
    double a[100];
    int n = 0;

    // try to read the numbers
    if (read_array(a, 100, &n) == -1) {
        printf("No valid numbers entered.\n");
        return 1;
    }

    // sort and print
    sort_array(a, n);
    display_array(a, n);

    return 0;
}