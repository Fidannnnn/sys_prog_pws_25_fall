/**
 * @file ex1.c
 * @brief Simple program that prints file type and permissions (ls -l style).
 *
 * This program takes one argument (file or directory) and prints:
 *  - the file type (directory, regular file, etc.)
 *  - the permission string in the -rwxr-xr-- format
 *
 * It uses stat() from <sys/stat.h>.  
 * Works on Linux/macOS, and also on Windows/MinGW (limited set of S_IS* macros).
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

// build a string like ls -l : -rwxr-xr--
/**
 * @brief Build a permissions string like the one printed by `ls -l`.
 *
 * The resulting string has length 10 (plus '\0'):
 *  - [0] file type character ('d', '-', 'l', ...)
 *  - [1..3] user permissions
 *  - [4..6] group permissions
 *  - [7..9] others permissions
 *
 * Example: "-rw-r--r--"
 *
 * @param mode  st_mode from struct stat
 * @param s     target string buffer (must be at least 11 bytes)
 */
void build_perm_string(mode_t mode, char *s) {
    // file type
    if (S_ISREG(mode)) s[0] = '-';
    else if (S_ISDIR(mode)) s[0] = 'd';

#ifdef S_ISLNK
    else if (S_ISLNK(mode)) s[0] = 'l';
#endif

    else if (S_ISCHR(mode)) s[0] = 'c';
    else if (S_ISBLK(mode)) s[0] = 'b';
    else if (S_ISFIFO(mode)) s[0] = 'p';

#ifdef S_ISSOCK
    else if (S_ISSOCK(mode)) s[0] = 's';
#endif

    else s[0] = '?';

    // user
    s[1] = (mode & S_IRUSR) ? 'r' : '-';
    s[2] = (mode & S_IWUSR) ? 'w' : '-';
    s[3] = (mode & S_IXUSR) ? 'x' : '-';

    // group
    s[4] = (mode & S_IRGRP) ? 'r' : '-';
    s[5] = (mode & S_IWGRP) ? 'w' : '-';
    s[6] = (mode & S_IXGRP) ? 'x' : '-';

    // others
    s[7] = (mode & S_IROTH) ? 'r' : '-';
    s[8] = (mode & S_IWOTH) ? 'w' : '-';
    s[9] = (mode & S_IXOTH) ? 'x' : '-';

    s[10] = '\0';
}


/**
 * @brief Return a human-readable string describing the file type.
 *
 * @param mode  st_mode from stat()
 * @return const char*   Human readable type name.
 */
const char *file_type(mode_t mode) {
    if (S_ISREG(mode)) return "regular file";
    if (S_ISDIR(mode)) return "directory";

#ifdef S_ISLNK
    if (S_ISLNK(mode)) return "symbolic link";
#endif

    if (S_ISCHR(mode)) return "character device";
    if (S_ISBLK(mode)) return "block device";
    if (S_ISFIFO(mode)) return "FIFO/pipe";

#ifdef S_ISSOCK
    if (S_ISSOCK(mode)) return "socket";
#endif

    return "unknown";
}

/**
 * @brief Main entry point.  
 *
 * Takes one argument and prints its type + permissions.
 *
 * @param argc number of command line arguments
 * @param argv argument vector
 * @return int exit status (0 success, 1 error)
 */
int main(int argc, char *argv[]) {
    struct stat st;
    char perms[11];

    // check args
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_or_directory>\n", argv[0]);
        return 1;
    }

    // get metadata
    if (stat(argv[1], &st) < 0) {
        perror("stat");
        return 1;
    }

    build_perm_string(st.st_mode, perms);

    // print a small summary
    printf("Path: %s\n", argv[1]);
    printf("Type: %s\n", file_type(st.st_mode));
    printf("Perm: %s\n", perms);

    return 0;
}
