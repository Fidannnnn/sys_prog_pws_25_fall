/**
 * @file ex1.c
 * @brief Split PATH into components and implement a simple which command.
 *
 * Without arguments:
 *   - prints all directories from PATH (one per line).
 *
 * With one argument (a command name):
 *   - searches an executable with that name in PATH
 *   - if found, prints full path (like `which`), otherwise prints an error.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * @brief Split a ':'-separated list into an array of strings.
 *
 * Example input: "/bin:/usr/bin:/usr/local/bin"
 *
 * The function allocates an array of char* and duplicates each component.
 * Caller must free the array and each element.
 *
 * @param s        input string (PATH-like)
 * @param count    output: number of elements
 * @return char**  array of strings, or NULL if s is NULL or empty
 */
char **split_path(const char *s, int *count) {
    char *copy;
    char *p;
    char *token;
    char **result = NULL;
    int n = 0;
    int i = 0;

    if (s == NULL || s[0] == '\0') {
        if (count) *count = 0;
        return NULL;
    }

    // work on a copy because strtok modifies the string
    copy = strdup(s);
    if (copy == NULL) {
        if (count) *count = 0;
        return NULL;
    }

    // first pass: count components
    p = copy;
    while ((token = strtok(p, ":")) != NULL) {
        n++;
        p = NULL; // next calls use NULL
    }

    free(copy);

    if (n == 0) {
        if (count) *count = 0;
        return NULL;
    }

    // second pass: actually split and store
    copy = strdup(s);
    if (copy == NULL) {
        if (count) *count = 0;
        return NULL;
    }

    result = malloc(n * sizeof(char *));
    if (result == NULL) {
        free(copy);
        if (count) *count = 0;
        return NULL;
    }

    p = copy;
    while ((token = strtok(p, ":")) != NULL) {
        result[i] = strdup(token);
        if (result[i] == NULL) {
            // free everything on failure
            for (int j = 0; j < i; j++) free(result[j]);
            free(result);
            free(copy);
            if (count) *count = 0;
            return NULL;
        }
        i++;
        p = NULL;
    }

    free(copy);
    if (count) *count = n;
    return result;
}

/**
 * @brief Free the array returned by split_path().
 *
 * @param dirs   array of strings
 * @param count  number of elements
 */
void free_split(char **dirs, int count) {
    if (dirs == NULL) return;
    for (int i = 0; i < count; i++) {
        free(dirs[i]);
    }
    free(dirs);
}

/**
 * @brief Print all PATH components (one per line).
 */
void print_path_dirs(void) {
    const char *path = getenv("PATH");
    char **dirs;
    int n;

    if (path == NULL) {
        printf("PATH is not set.\n");
        return;
    }

    dirs = split_path(path, &n);
    if (dirs == NULL || n == 0) {
        printf("PATH is empty.\n");
        return;
    }

    // print each directory
    for (int i = 0; i < n; i++) {
        printf("%s\n", dirs[i]);
    }

    free_split(dirs, n);
}

/**
 * @brief Simple implementation of `which cmd`.
 *
 * Looks for `cmd` in each directory mentioned in PATH.
 * Uses access() to check if the file exists and is executable.
 *
 * @param cmd command name
 */
void do_which(const char *cmd) {
    const char *path = getenv("PATH");
    char **dirs;
    int n;
    char buf[1024];

    if (path == NULL) {
        fprintf(stderr, "PATH is not set, cannot search.\n");
        return;
    }

    dirs = split_path(path, &n);
    if (dirs == NULL || n == 0) {
        fprintf(stderr, "PATH is empty, cannot search.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        // build "dir/cmd"
        snprintf(buf, sizeof(buf), "%s/%s", dirs[i], cmd);
        if (access(buf, X_OK) == 0) {
            printf("%s\n", buf);
            free_split(dirs, n);
            return;
        }
    }

    fprintf(stderr, "%s: not found in PATH\n", cmd);
    free_split(dirs, n);
}

int main(int argc, char *argv[]) {

    if (argc == 1) {
        // just dump PATH
        print_path_dirs();
    } else if (argc == 2) {
        // do which
        do_which(argv[1]);
    } else {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  %s          (print PATH dirs)\n", argv[0]);
        fprintf(stderr, "  %s cmd_name (which-like search)\n", argv[0]);
        return 1;
    }

    return 0;
}