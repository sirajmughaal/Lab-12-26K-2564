#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, total, min_idx, idx, val;
    int *stock;
    float avg;

    printf("categories: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("invalid input\n");
        return 1;
    }

    stock = (int *)malloc(n * sizeof(int));
    if (stock == NULL) {
        printf("malloc failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("stock %d: ", i);
        scanf("%d", &stock[i]);
    }

    total = 0;
    min_idx = 0;
    for (i = 0; i < n; i++) {
        total += stock[i];
        if (stock[i] < stock[min_idx]) {
            min_idx = i;
        }
    }

    avg = (float)total / n;
    printf("total: %d\n", total);
    printf("avg: %.2f\n", avg);
    printf("lowest index: %d\n", min_idx);

    printf("update index: ");
    scanf("%d", &idx);

    if (idx >= 0 && idx < n) {
        printf("new stock: ");
        scanf("%d", &val);
        stock[idx] = val;
        printf("updated: %d\n", stock[idx]);
    } else {
        printf("invalid index\n");
    }

    free(stock);
    stock = NULL;
    return 0;
}
