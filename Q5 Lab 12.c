#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void countCats(const char *s, int *up, int *low, int *dig, int *spec) {
    int i;
    unsigned char c;
    *up = 0;
    *low = 0;
    *dig = 0;
    *spec = 0;

    for (i = 0; s[i] != '\0'; i++) {
        c = (unsigned char)s[i];
        if (c >= 65 && c <= 90) {
            (*up)++;
        } else if (c >= 97 && c <= 122) {
            (*low)++;
        } else if (c >= 48 && c <= 57) {
            (*dig)++;
        } else if (c > 32 && c < 127) {
            (*spec)++;
        }
    }
}

float calcSimilarity(const char *pat, const char *att) {
    int p[4], a[4], i, matched, active, lo, hi;
    float ratio_sum;

    countCats(pat, &p[0], &p[1], &p[2], &p[3]);
    countCats(att, &a[0], &a[1], &a[2], &a[3]);

    matched = 0;
    active = 0;
    ratio_sum = 0.0f;

    for (i = 0; i < 4; i++) {
        if (p[i] > 0) {
            active++;
            if (a[i] > 0) {
                matched++;
                lo = a[i] < p[i] ? a[i] : p[i];
                hi = a[i] > p[i] ? a[i] : p[i];
                ratio_sum += (float)lo / (float)hi;
            }
        }
    }

    if (active == 0) {
        return 0.0f;
    }

    return ((float)matched / active) * 50.0f + (ratio_sum / active) * 50.0f;
}

int main() {
    int n, i, j, best;
    char *pattern, **attempts;
    float *scores;
    char buf[256];

    printf("participants: ");
    scanf("%d", &n);
    getchar();

    if (n <= 0) {
        printf("invalid count\n");
        return 1;
    }

    printf("pattern: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';

    pattern = (char *)malloc((strlen(buf) + 1) * sizeof(char));
    if (pattern == NULL) {
        printf("alloc failed\n");
        return 1;
    }
    strcpy(pattern, buf);

    attempts = (char **)malloc(n * sizeof(char *));
    scores = (float *)malloc(n * sizeof(float));
    if (attempts == NULL || scores == NULL) {
        printf("alloc failed\n");
        free(pattern);
        free(attempts);
        free(scores);
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("attempt %d: ", i + 1);
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';

        attempts[i] = (char *)malloc((strlen(buf) + 1) * sizeof(char));
        if (attempts[i] == NULL) {
            printf("alloc failed\n");
            for (j = 0; j < i; j++) {
                free(attempts[j]);
            }
            free(attempts);
            free(scores);
            free(pattern);
            return 1;
        }
        strcpy(attempts[i], buf);
        scores[i] = calcSimilarity(pattern, attempts[i]);
    }

    best = 0;
    printf("\nscores:\n");
    for (i = 0; i < n; i++) {
        printf("%s: %.2f%%\n", attempts[i], scores[i]);
        if (scores[i] > scores[best]) {
            best = i;
        }
    }

    printf("best: %s (%.2f%%)\n", attempts[best], scores[best]);

    for (i = 0; i < n; i++) {
        free(attempts[i]);
        attempts[i] = NULL;
    }
    free(attempts);
    attempts = NULL;

    free(scores);
    scores = NULL;

    free(pattern);
    pattern = NULL;
    return 0;
}
