/**
 * @file ex2.c
 * @brief Simple ls-like command: lists all files in a directory (non-hidden).
 *
 * This program takes exactly one argument: the name of a directory.
 * It prints all visible entries inside that directory (same behavior as `ls`,
 * except it prints one name per line, and does NOT show entries starting
 * with a dot: `.`, `..`, and all hidden files).
 *
 * It uses opendir(), readdir(), closedir() from <dirent.h>.
 */
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

// simple ls: list all entries in a dir, except ones starting with '.'
/**
 * @brief Entry point. Lists the contents of a directory.
 *
 * Expects exactly one argument.  
 * Prints an error if:
 *  - argument count is wrong
 *  - the path is not a directory
 *  - the directory cannot be opened
 *
 * Hidden files (names beginning with '.') are skipped.
 *
 * @param argc number of command-line arguments
 * @param argv array of arguments
 * @return int 0 on success, 1 on error
 */
int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *ent;

    // expecting exactly one directory name
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    dir = opendir(argv[1]);
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    // read all entries
    while ((ent = readdir(dir)) != NULL) {
        // ignore hidden files (including . and ..)
        if (ent->d_name[0] == '.') {
            continue;
        }

        printf("%s\n", ent->d_name);
    }

    closedir(dir);
    return 0;
}
