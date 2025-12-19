#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CHUNK 4096

static int tail_file(const char *path, long n) {
    FILE *fp = fopen(path, "rb");
    if (!fp) { perror(path); return 1; }

    // go to end of file to know its size
    if (fseeko(fp, 0, SEEK_END) != 0) { perror("fseeko"); fclose(fp); return 1; }
    off_t size = ftello(fp);
    if (size < 0) { perror("ftello"); fclose(fp); return 1; }

    // nothing to print if file is empty or n is invalid
    if (n <= 0 || size == 0) {
        fclose(fp);
        return 0;
    }

    // start scanning from the end
    off_t pos = size;
    long nl_found = 0;
    off_t start = 0;
    char buf[CHUNK];

    // read backwards in chunks and count newlines
    while (pos > 0 && nl_found <= n) {
        size_t want = (pos >= CHUNK) ? CHUNK : (size_t)pos;
        pos -= want;

        if (fseeko(fp, pos, SEEK_SET) != 0) { perror("fseeko"); fclose(fp); return 1; }
        size_t got = fread(buf, 1, want, fp);

        if (got != want) {
            if (ferror(fp)) { perror("fread"); fclose(fp); return 1; }
        }

        // check this chunk from end to start
        for (ssize_t i = (ssize_t)got - 1; i >= 0; --i) {
            if (buf[i] == '\n') {
                nl_found++;
                // found the line where we should start printing
                if (nl_found == n + 1) {
                    start = pos + i + 1;
                    goto found_start;
                }
            }
        }
    }

found_start:
    // move to the position where printing should begin
    if (fseeko(fp, start, SEEK_SET) != 0) { perror("fseeko"); fclose(fp); return 1; }

    // print everything from that point to the end
    size_t r;
    while ((r = fread(buf, 1, sizeof(buf), fp)) > 0) {
        if (fwrite(buf, 1, r, stdout) != r) { perror("fwrite"); fclose(fp); return 1; }
    }

    fclose(fp);
    return 0;
}

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s [-n LINES] file...\n", prog);
}

int main(int argc, char **argv) {
    long n = 10;  // default number of lines
    int opt;

    // parse -n option
    while ((opt = getopt(argc, argv, "n:")) != -1) {
        switch (opt) {
            case 'n': {
                char *end = NULL;
                n = strtol(optarg, &end, 10);
                if (!optarg[0] || (end && *end)) {
                    fprintf(stderr, "Invalid number for -n: %s\n", optarg);
                    return 2;
                }
                break;
            }
            default:
                usage(argv[0]);
                return 2;
        }
    }

    // no file given
    if (optind >= argc) {
        usage(argv[0]);
        fprintf(stderr, "error: at least one file is required\n");
        return 2;
    }

    int rc = 0;
    int multiple = (argc - optind) > 1;

    // handle multiple file arguments (tail does this too)
    for (int i = optind; i < argc; ++i) {
        const char *path = argv[i];

        if (multiple) {
            if (i > optind) putchar('\n');
            printf("file: %s\n", path);
        }

        // run tail on this file
        if (tail_file(path, n) != 0)
            rc = 1;
    }

    return rc;
}
