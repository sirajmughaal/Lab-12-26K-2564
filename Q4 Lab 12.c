#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int containsDigit(char *str) {
    int i;
    if (str == NULL) {
        return 0;
    }
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            return 1;
        }
    }
    return 0;
}

int main() {
    int n, i, j;
    char **users;
    char buf[200];

    printf("count: ");
    scanf("%d", &n);
    getchar();

    if (n <= 0) {
        printf("invalid count\n");
        return 1;
    }

    users = (char **)malloc(n * sizeof(char *));
    if (users == NULL) {
        printf("alloc failed\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("username %d: ", i + 1);
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';

        users[i] = (char *)malloc((strlen(buf) + 1) * sizeof(char));
        if (users[i] == NULL) {
            printf("alloc failed\n");
            for (j = 0; j < i; j++) {
                free(users[j]);
            }
            free(users);
            return 1;
        }
        strcpy(users[i], buf);
    }

    for (i = 0; i < n; i++) {
        if (containsDigit(users[i])) {
            free(users[i]);
            users[i] = NULL;
        }
    }

    printf("\nvalid usernames:\n");
    for (i = 0; i < n; i++) {
        if (users[i] != NULL) {
            printf("%s\n", users[i]);
        }
    }

    for (i = 0; i < n; i++) {
        if (users[i] != NULL) {
            free(users[i]);
            users[i] = NULL;
        }
    }
    free(users);
    users = NULL;
    return 0;
}
