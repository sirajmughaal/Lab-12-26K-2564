#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, total, max_idx, idx, val;
    int *ratings;
    float avg;

    printf("categories: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("invalid input\n");
        return 1;
    }

    ratings = (int *)malloc(n * sizeof(int));
    if (ratings == NULL) {
        printf("alloc failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("ratings %d: ", i);
        scanf("%d", &ratings[i]);
    }

    total = 0;
    max_idx = 0;
    for (i = 0; i < n; i++) {
        total += ratings[i];
        if (ratings[i] > ratings[max_idx]) {
            max_idx = i;
        }
    }

    avg = (float)total / n;
    printf("total: %d\n", total);
    printf("avg: %.2f\n", avg);
    printf("highest category: %d\n", max_idx);

    printf("update index: ");
    scanf("%d", &idx);

    if (idx >= 0 && idx < n) {
        printf("new count: ");
        scanf("%d", &val);
        ratings[idx] = val;

        total = 0;
        max_idx = 0;
        for (i = 0; i < n; i++) {
            total += ratings[i];
            if (ratings[i] > ratings[max_idx]) {
                max_idx = i;
            }
        }
        avg = (float)total / n;

        printf("\nupdated:\n");
        printf("total: %d\n", total);
        printf("avg: %.2f\n", avg);
        printf("highest category: %d\n", max_idx);
    } else {
        printf("invalid index\n");
    }

    free(ratings);
    ratings = NULL;
    return 0;
}
