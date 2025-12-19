/**
 * @file io.c
 * @brief Simple custom I/O layer using system calls and a buffered MYFILE struct.
 *
 * This file implements:
 *  - my_open  : open a file in read or write mode
 *  - my_fflush: flush the write buffer
 *  - my_getc  : buffered character input
 *  - my_putc  : buffered character output
 *  - my_close : close the file and flush if needed
 *
 * It is a small reimplementation of stdio-style functions, but using file
 * descriptors (open/read/write/close) and our own MYFILE structure.
 */

#include "io.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

// open a file in "r" or "w" mode (basic version)
/**
 * @brief Open a file and return a MYFILE* wrapper.
 *
 * Supports only "r" (read) and "w" (write) modes.
 * Internally uses open() and initializes a MYFILE structure with a buffer.
 *
 * @param path path to the file
 * @param mode string "r" or "w"
 * @return MYFILE* pointer on success, NULL on error (open failed or bad mode)
 */
MYFILE *my_open(const char *path, const char *mode) {
    int fd;
    int m;

    // decide the mode
    if (mode[0] == 'r' && mode[1] == '\0') {
        fd = open(path, O_RDONLY);
        m = MY_READ;
    } else if (mode[0] == 'w' && mode[1] == '\0') {
        fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        m = MY_WRITE;
    } else {
        return NULL;  // unsupported mode
    }

    if (fd < 0) return NULL; // open failed

    // allocate the struct
    MYFILE *f = malloc(sizeof(MYFILE));
    if (f == NULL) {
        close(fd);
        return NULL;
    }

    // init everything
    f->fd = fd;
    f->mode = m;
    f->pos = 0;
    f->len = 0;
    f->eof = 0;
    f->error = 0;

    return f;
}

// flush buffer (only for write mode)
/**
 * @brief Flush the write buffer of a MYFILE.
 *
 * Writes all pending bytes in the buffer to the underlying file descriptor.
 * Only does something if the file is opened in write mode.
 *
 * @param f pointer to MYFILE structure
 */
void my_fflush(MYFILE *f) {
    int written = 0;

    if (f == NULL) return;
    if (f->mode != MY_WRITE) return;

    // write everything from the buffer
    while (written < f->len) {
        ssize_t w = write(f->fd, f->buf + written, f->len - written);
        if (w < 0) {
            f->error = 1;
            break;
        }
        written += (int)w;
    }

    // reset buffer
    f->pos = 0;
    f->len = 0;
}

// read one char (buffered)
/**
 * @brief Read one character from a MYFILE (buffered).
 *
 * Uses an internal buffer to reduce the number of read() system calls.
 * When the buffer is empty, it calls read() to refill it.
 *
 * @param f pointer to MYFILE structure (must be opened in read mode)
 * @return int next character as an unsigned char cast to int,
 *         or EOF on end-of-file or error.
 */
int my_getc(MYFILE *f) {
    unsigned char c;

    if (f == NULL) return EOF;
    if (f->mode != MY_READ) return EOF;
    if (f->eof) return EOF;

    // fill buffer if empty
    if (f->pos >= f->len) {
        ssize_t r = read(f->fd, f->buf, MY_BUFSIZE);
        if (r <= 0) {
            if (r == 0) f->eof = 1;
            else f->error = 1;
            return EOF;
        }
        f->len = (int)r;
        f->pos = 0;
    }

    // return next char
    c = (unsigned char)f->buf[f->pos];
    f->pos++;

    return (int)c;
}

// write one char (buffered)
/**
 * @brief Write one character to a MYFILE (buffered).
 *
 * The character is first stored in the internal buffer.
 * When the buffer is full, my_fflush() is called automatically.
 *
 * @param c character to write (passed as int, like putc)
 * @param f pointer to MYFILE structure (must be opened in write mode)
 * @return int written character cast to unsigned char, or EOF on error
 */
int my_putc(int c, MYFILE *f) {
    if (f == NULL) return EOF;
    if (f->mode != MY_WRITE) return EOF;

    // buffer full => flush
    if (f->len >= MY_BUFSIZE) {
        my_fflush(f);
        if (f->error) return EOF;
    }

    // write into buffer
    f->buf[f->len] = (char)c;
    f->len++;

    return (unsigned char)c;
}

// close file, flush if needed
/**
 * @brief Close a MYFILE and free its resources.
 *
 * If the file is in write mode, any remaining bytes in the buffer are flushed
 * before closing the file descriptor.
 *
 * @param f pointer to MYFILE structure
 * @return int 0 on success, EOF on error during flush or close
 */
int my_close(MYFILE *f) {
    int ret = 0;

    if (f == NULL) return 0;

    // flush remaining bytes
    if (f->mode == MY_WRITE && f->len > 0) {
        my_fflush(f);
        if (f->error) ret = EOF;
    }

    // close descriptor
    if (close(f->fd) < 0) {
        ret = EOF;
    }

    free(f);
    return ret;
}
