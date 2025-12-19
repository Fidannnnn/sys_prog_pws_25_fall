/**
 * @file ex3.c
 * @brief Implementation of my_ttyname() using st_dev and st_ino.
 *
 * Given a file descriptor, we search in /dev and /dev/pts to find
 * a device file that has the same st_dev and st_ino. If found, we
 * return its full path as a static string, otherwise we return NULL.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>

/**
 * @brief Helper: search one directory for a device matching st_dev + st_ino.
 *
 * @param dirpath  directory to search (e.g. "/dev" or "/dev/pts")
 * @param dev      device id from fstat(fd).st_dev
 * @param ino      inode from fstat(fd).st_ino
 * @param out      buffer where we store the found path
 * @param outsz    size of out buffer
 * @return int     0 if found, -1 if not found or error
 */
static int search_dir_for_tty(const char *dirpath, dev_t dev, ino_t ino,
                              char *out, size_t outsz) {
    DIR *d;
    struct dirent *ent;
    struct stat st;
    char path[PATH_MAX];

    d = opendir(dirpath);
    if (d == NULL) {
        return -1;
    }

    while ((ent = readdir(d)) != NULL) {
        // skip . and ..
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", dirpath, ent->d_name);

        if (stat(path, &st) == 0) {
            if (st.st_dev == dev && st.st_ino == ino) {
                // found it
                strncpy(out, path, outsz - 1);
                out[outsz - 1] = '\0';
                closedir(d);
                return 0;
            }
        }
    }

    closedir(d);
    return -1;
}

/**
 * @brief Custom version of ttyname().
 *
 * Takes a file descriptor and tries to find its name by comparing the
 * st_dev and st_ino fields with character devices in /dev and /dev/pts.
 *
 * @param fd file descriptor (0, 1, 2, etc.)
 * @return char* static string with path, or NULL if not found / not a tty.
 */
char *my_ttyname(int fd) {
    static char buf[PATH_MAX];
    struct stat st;
    dev_t dev;
    ino_t ino;

    // get info about this fd
    if (fstat(fd, &st) < 0) {
        return NULL;
    }

    dev = st.st_dev;
    ino = st.st_ino;

    // search in /dev
    if (search_dir_for_tty("/dev", dev, ino, buf, sizeof(buf)) == 0) {
        return buf;
    }

    // under Linux terminals usually live in /dev/pts
    if (search_dir_for_tty("/dev/pts", dev, ino, buf, sizeof(buf)) == 0) {
        return buf;
    }

    return NULL;
}


int main(void) {
    char *name;

    printf("my_ttyname(0): ");
    name = my_ttyname(0);
    if (name) printf("%s\n", name);
    else printf("(not a tty or not found)\n");

    printf("my_ttyname(1): ");
    name = my_ttyname(1);
    if (name) printf("%s\n", name);
    else printf("(not a tty or not found)\n");

    printf("my_ttyname(2): ");
    name = my_ttyname(2);
    if (name) printf("%s\n", name);
    else printf("(not a tty or not found)\n");

    return 0;
}
