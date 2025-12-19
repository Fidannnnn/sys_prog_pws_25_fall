#include <stdio.h>

int main(void) {
    char in[200], out[800];
    int i = 0, j = 0, choice;
    unsigned char c;

    printf("Choose an option:\n");
    printf("1 - Enter your own text\n");
    printf("2 - Use static text example\n");
    printf("Your choice: ");
    if (scanf("%d", &choice) != 1) return 1;

    getchar(); 

    if (choice == 1) {
        printf("Enter a string: ");
        if (!fgets(in, sizeof(in), stdin)) return 1;
    } else {
        snprintf(in, sizeof(in), "Hello\tWorld!\nThis is a test with \\ and \" characters.");
        printf("Using static text: %s\n", in);
    }

    while ((c = in[i++])) {
        switch (c) {
            case '\n': out[j++]='\\'; out[j++]='n'; break;
            case '\r': out[j++]='\\'; out[j++]='r'; break;
            case '\t': out[j++]='\\'; out[j++]='t'; break;
            case '\b': out[j++]='\\'; out[j++]='b'; break;
            case '\\': out[j++]='\\'; out[j++]='\\'; break;
            case '\"': out[j++]='\\'; out[j++]='\"'; break;
            default:
                if (c < 32 || c > 126)
                    j += sprintf(&out[j], "\\%03o", c);
                else
                    out[j++] = c;
        }
    }
    out[j] = '\0';

    printf("\nC representation:\n%s\n", out);
    return 0;
}
