#include <stdio.h>
#include <string.h>

int main() {
    char text[100];
    char copied[100];

    printf("string: ");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        strncpy(copied, text, sizeof(copied) - 1);
        copied[sizeof(copied) - 1] = '\0';

        printf("\ncopied:\n");
        puts(copied);

        printf("len: %zu\n", strlen(copied)-1);
    } else {
        printf("Error\n");
    }

    return 0;
}
