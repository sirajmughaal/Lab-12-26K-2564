#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int n, i, j, total_chars, max_len, len;
    char **list, **tmp, *longest, *p;
    char buf[500];

    printf("feedback count: ");
    scanf("%d", &n);
    getchar();

    if (n <= 0) {
        printf("invalid count\n");
        return 1;
    }

    list = NULL;

    for (i = 0; i < n; i++) {
        tmp = (char **)realloc(list, (i + 1) * sizeof(char *));
        if (tmp == NULL) {
            printf("realloc failed\n");
            for (j = 0; j < i; j++) {
                free(list[j]);
            }
            free(list);
            return 1;
        }
        list = tmp;

        printf("entry %d: ", i + 1);
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';

        list[i] = (char *)malloc((strlen(buf) + 1) * sizeof(char));
        if (list[i] == NULL) {
            printf("alloc failed\n");
            for (j = 0; j < i; j++) {
                free(list[j]);
            }
            free(list);
            return 1;
        }
        strcpy(list[i], buf);
    }

    total_chars = 0;
    longest = list[0];
    max_len = 0;

    for (i = 0; i < n; i++) {
        p = list[i];
        len = 0;
        while (*p != '\0') {
            len++;
            total_chars++;
            p++;
        }
        if (len > max_len) {
            max_len = len;
            longest = list[i];
        }
    }

    printf("\nall entries:\n");
    for (i = 0; i < n; i++) {
        printf("%s\n", list[i]);
    }

    printf("total chars: %d\n", total_chars);
    printf("longest: %s\n", longest);

    for (i = 0; i < n; i++) {
        free(list[i]);
        list[i] = NULL;
    }
    free(list);
    list = NULL;
    return 0;
}
