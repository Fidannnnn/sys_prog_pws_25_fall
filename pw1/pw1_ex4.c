#include <stdio.h>

int main(void) {
    char in[800], out[800];
    int i = 0, j = 0, choice;

    printf("Choose an option:\n");
    printf("1 - Enter your own C-style text (e.g., Hello\\tWorld\\n)\n");
    printf("2 - Use static text example\n");
    printf("Your choice: ");
    if (scanf("%d", &choice) != 1) return 1;
    getchar();

    if (choice == 1) {
        printf("Enter a C-style string: ");
        if (!fgets(in, sizeof(in), stdin)) return 1;
    } else {
        snprintf(in, sizeof(in),
                 "Hello\\tWorld\\nThis is octal A: \\101, a quote: \\\" and a backslash: \\\\.");
        printf("Using static text: %s\n", in);
    }

    while (in[i] != '\0') {
        if (in[i] == '\\') {
            i++;
            if (in[i] == '\0') { out[j++]='\\'; break; }
            switch (in[i]) {
                case 'n':  out[j++] = '\n'; break;
                case 'r':  out[j++] = '\r'; break;
                case 't':  out[j++] = '\t'; break;
                case 'b':  out[j++] = '\b'; break;
                case '\\': out[j++] = '\\'; break;
                case '\"': out[j++] = '\"'; break;
                default:
                    if (in[i] >= '0' && in[i] <= '7') {
                        int val = 0, k = 0;
                        while (k < 3 && in[i] >= '0' && in[i] <= '7') {
                            val = (val << 3) + (in[i] - '0');
                            i++; k++;
                        }
                        i--;             
                        out[j++] = (char)val;
                    } else {
                        out[j++] = '\\';
                        out[j++] = in[i];
                    }
            }
        } else {
            out[j++] = in[i];
        }
        i++;
    }
    out[j] = '\0';

    printf("\nTranslated string (actual characters):\n%s\n", out);
    return 0;
}
