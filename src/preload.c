#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char fd_prefix[] = "/proc/self/fd/";
static const char apk_link[] = "/memfd:floaty-egui.apk (deleted)";

static bool check_apk_path(const char *path) {
    char target[sizeof(apk_link)];
    ssize_t length = readlinkat(AT_FDCWD, path, target, sizeof(target));

    return length == (ssize_t)(sizeof(apk_link) - 1) &&
           memcmp(target, apk_link, sizeof(apk_link) - 1) == 0;
}

static int try_dup_apk(const char *path) {
    if (!check_apk_path(path)) {
        return -1;
    }

    const char *number = path + sizeof(fd_prefix) - 1;

    if (*number < '0' || *number > '9' || (*number == '0' && number[1])) {
        return -1;
    }

    char *end;
    long fd = strtol(number, &end, 10);

    if (*end != '\0' || fd > INT_MAX) {
        return -1;
    }

    // Check the duplicate so concurrent FD reuse cannot change the file being checked.
    int copy = dup((int) fd);

    if (copy < 0) {
        return -1;
    }

    char copy_path[64];

    snprintf(copy_path, sizeof(copy_path), "%s%d", fd_prefix, copy);

    if (check_apk_path(copy_path)) {
        return copy;
    }

    close(copy);
    return -1;
}

int open(const char *path, int flags, ...) {
    if (flags == O_RDONLY && strncmp(path, fd_prefix, sizeof(fd_prefix) - 1) == 0) {
        int fd = try_dup_apk(path);

        if (fd >= 0) {
            return fd;
        }
    }

    mode_t mode = 0;

    if ((flags & O_CREAT) || (flags & O_TMPFILE) == O_TMPFILE) {
        va_list args;
        va_start(args, flags);
        mode = va_arg(args, mode_t);
        va_end(args);
    }

    return openat(AT_FDCWD, path, flags, mode);
}
