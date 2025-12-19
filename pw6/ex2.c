/**
 * @file ex2.c
 * @brief Simple chdir-like command using CDPATH.
 *
 * This program changes its own working directory based on:
 *  - the argument given (target directory)
 *  - the content of the CDPATH environment variable (like shells do).
 *
 * Note: it only changes the directory of THIS process. When it returns
 * to the shell, the shell's current working directory is unchanged.
 * This is why an external chdir command cannot work like the shell builtin.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

/**
 * @brief Split a ':'-separated list into an array of strings.
 *
 * Same as in ex1: used here for CDPATH.
 *
 * @param s      input string
 * @param count  output number of elements
 * @return char** allocated array (must be freed), or NULL
 */
static char **split_list(const char *s, int *count) {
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

    copy = strdup(s);
    if (copy == NULL) {
        if (count) *count = 0;
        return NULL;
    }

    p = copy;
    while ((token = strtok(p, ":")) != NULL) {
        n++;
        p = NULL;
    }

    free(copy);

    if (n == 0) {
        if (count) *count = 0;
        return NULL;
    }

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
 * @brief Free the array returned by split_list().
 */
static void free_list(char **list, int count) {
    if (list == NULL) return;
    for (int i = 0; i < count; i++) {
        free(list[i]);
    }
    free(list);
}

/**
 * @brief Try to change directory using CDPATH logic.
 *
 * @param target   directory name given by user (may be relative)
 * @return int     0 on success, -1 on failure
 */
static int do_chdir(const char *target) {
    const char *cdpath;
    char **dirs;
    int n;
    char buf[PATH_MAX];

    // first try as given
    if (chdir(target) == 0) {
        return 0;
    }

    // then try CDPATH entries if target is relative
    if (target[0] == '/') {
        // absolute path already failed
        return -1;
    }

    cdpath = getenv("CDPATH");
    if (cdpath == NULL || cdpath[0] == '\0') {
        return -1;
    }

    dirs = split_list(cdpath, &n);
    if (dirs == NULL || n == 0) {
        return -1;
    }

    for (int i = 0; i < n; i++) {
        snprintf(buf, sizeof(buf), "%s/%s", dirs[i], target);
        if (chdir(buf) == 0) {
            free_list(dirs, n);
            return 0;
        }
    }

    free_list(dirs, n);
    return -1;
}


int main(int argc, char *argv[]) {
    char cwd[PATH_MAX];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    if (do_chdir(argv[1]) != 0) {
        perror("chdir");
        return 1;
    }

    // show where we ended up (this is only for this process)
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("now in: %s\n", cwd);
    } else {
        perror("getcwd");
    }

    return 0;
}
