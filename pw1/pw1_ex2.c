#include <stdio.h>
#include <string.h>
#include <stdbool.h>

struct month {
    char name[10];
    int days;
} months[12] = {
    {"january", 31},
    {"february", 28},
    {"march", 31},
    {"april", 30},
    {"may", 31},
    {"june", 30},
    {"july", 31},
    {"august", 31},
    {"september", 30},
    {"october", 31},
    {"november", 30},
    {"december", 31}
};

int main() {
    char input[20];
    bool found = false;

    printf("enter the name of month: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0'; 

        for (int i = 0; i < 12; i++) {
            if (strcmp(input, months[i].name) == 0) {
                printf("month's: %d\n", i + 1);
                printf("num of days in month: %d\n", months[i].days);
                found = true;
                break;
            }
        }
        if (!found)
            printf("month doesnt exist.\n");
    }

    return 0;
}
