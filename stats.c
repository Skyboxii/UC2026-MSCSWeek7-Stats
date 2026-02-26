#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Compare function for qsort */
int compare_ints(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

/* Calculate mean */
double calculate_mean(int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return (double)sum / n;
}

/* Calculate median */
double calculate_median(int *arr, int n) {
    /* Work on a sorted copy */
    int *sorted = (int *)malloc(n * sizeof(int));
    memcpy(sorted, arr, n * sizeof(int));
    qsort(sorted, n, sizeof(int), compare_ints);

    double median;
    if (n % 2 == 0) {
        median = (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;
    } else {
        median = sorted[n / 2];
    }
    free(sorted);
    return median;
}

/* Calculate mode (prints all modes) */
void calculate_mode(int *arr, int n) {
    int *sorted = (int *)malloc(n * sizeof(int));
    memcpy(sorted, arr, n * sizeof(int));
    qsort(sorted, n, sizeof(int), compare_ints);

    int max_count = 0;
    int current_count = 1;

    /* First pass: find the maximum frequency */
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count > max_count) max_count = current_count;
            current_count = 1;
        }
    }
    if (current_count > max_count) max_count = current_count;

    /* Second pass: collect all values with max frequency */
    printf("Mode(s): ");
    current_count = 1;
    int first = 1;
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count == max_count) {
                if (!first) printf(", ");
                printf("%d (freq: %d)", sorted[i - 1], max_count);
                first = 0;
            }
            current_count = 1;
        }
    }
    if (current_count == max_count) {
        if (!first) printf(", ");
        printf("%d (freq: %d)", sorted[n - 1], max_count);
    }
    printf("\n");

    free(sorted);
}

int main() {
    int data[] = {4, 1, 2, 2, 3, 5, 3, 3, 7, 8, 1};
    int n = sizeof(data) / sizeof(data[0]);

    printf("=== C Statistics Calculator (Procedural) ===\n");
    printf("Data: ");
    for (int i = 0; i < n; i++) {
        printf("%d", data[i]);
        if (i < n - 1) printf(", ");
    }
    printf("\n\n");

    printf("Mean:   %.2f\n", calculate_mean(data, n));
    printf("Median: %.2f\n", calculate_median(data, n));
    calculate_mode(data, n);

    return 0;
}