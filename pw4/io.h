/**
 * @file io.h
 * @brief Header for a small custom buffered I/O library.
 *
 * Defines the MYFILE structure and the functions:
 *  - my_open
 *  - my_getc
 *  - my_putc
 *  - my_fflush
 *  - my_close
 *
 * These functions act like a very small subset of stdio (FILE* and friends),
 * but are implemented on top of file descriptors and system calls.
 */

#ifndef IO_H
#define IO_H

#define MY_BUFSIZE 4096

#define MY_READ  1
#define MY_WRITE 2

#ifndef EOF
#define EOF (-1)
#endif

/**
 * @brief Simple structure representing an open file with a buffer.
 *
 * This is a simplified reimplementation of FILE from stdio.
 * It stores:
 *  - a file descriptor
 *  - the I/O mode (read/write)
 *  - a fixed-size buffer
 *  - current position and length in the buffer
 *  - EOF and error flags
 */
typedef struct {
    int fd;                 // file descriptor
    int mode;               // MY_READ or MY_WRITE
    char buf[MY_BUFSIZE];   // buffer
    int pos;                // current position in buffer
    int len;                // number of valid bytes in buffer
    int eof;                // eof flag
    int error;              // error flag
} MYFILE;

/**
 * @brief Open a file and wrap it into MYFILE.
 *
 * @param path path to the file
 * @param mode "r" for read, "w" for write
 * @return MYFILE* pointer on success, NULL on error
 */
MYFILE *my_open(const char *path, const char *mode);

/**
 * @brief Buffered character input.
 *
 * @param f pointer to MYFILE opened in read mode
 * @return int character as unsigned char converted to int, or EOF
 */
int my_getc(MYFILE *f);

/**
 * @brief Buffered character output.
 *
 * @param c character to write
 * @param f pointer to MYFILE opened in write mode
 * @return int written character, or EOF on error
 */
int my_putc(int c, MYFILE *f);

/**
 * @brief Flush the write buffer of a MYFILE.
 *
 * @param f pointer to MYFILE
 */
void my_fflush(MYFILE *f);

/**
 * @brief Close a MYFILE and free memory.
 *
 * @param f pointer to MYFILE
 * @return int 0 on success, EOF on error
 */
int my_close(MYFILE *f);

#endif
