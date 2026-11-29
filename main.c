#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define i8 char
#define u8 unsigned char
#define u64 uint64_t
#define i64 int64_t

int main(int argc, char** argv) {
    if (argc < 2) {
        goto error;
    }
    u8 width = 4;
    u64 offset = 0;
    i64 limit = -1;
    for (u8 i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--width") == 0 || strcmp(argv[i], "-w") == 0) {
            if (argc < i) {
                goto error;
            }
            i += 1;
            errno = 0;
            long n = strtol(argv[i], NULL, 10);
            if (errno != 0 || n > 255 || n < 1) {
                goto error;
            }
            width = (u8) n;
        }
        if (strcmp(argv[i], "--offset") == 0 || strcmp(argv[i], "-o") == 0) {
            if (argc < i) {
                goto error;
            }
            i += 1;
            errno = 0;
            u64 n = (u64) strtol(argv[i], NULL, 10);
            if (errno != 0) {
                goto error;
            }
            offset = n;
        }
        if (strcmp(argv[i], "--limit") == 0 || strcmp(argv[i], "-l") == 0) {
            if (argc < i) {
                goto error;
            }
            i += 1;
            errno = 0;
            u64 n = (u64) strtol(argv[i], NULL, 10);
            if (errno != 0) {
                goto error;
            }
            limit = n;
        }
    }
    FILE* f = fopen(argv[1], "r");
    if (f == NULL) {
        goto unexp_error;
    }
    i8 c = 0;
    u64 counter = 0;
    for (u8 i = 0; i < width; i++) {
        printf("*       ");
    }
    putc('\n', stdout);
    // Skip first <offset> bytes
    if (fseek(f, offset, SEEK_SET) != 0) {
        goto unexp_error;
    }
    // Read bytes from the file
    // If limit = -1 read all of them, otherwise read <limit> bytes
    while ((c = fgetc(f)) != EOF && (limit < 0 || counter < (u64) limit)) {
        for (u8 i = 0; i < 8; i++) {
            u8 bit = (c & 128) >> 7;
            putc(bit ? '1' : '0', stdout);
            c <<= 1;
        }
        counter ++;
        if (counter % width == 0) {
            putc('\n', stdout);
        }
    }
    if (counter % width != 0) {
        putc('\n', stdout);
    }
    return 0;
error:
    printf("Usage: binv [--width <1 <= n <= 255>] [--offset <bytes>] [--limit <bytes>] <path>\n");
    return 1;
unexp_error:
    printf("An error has occurred.\n");
    return 1;
}