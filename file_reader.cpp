#include "tree_header.h"

size_t StreamFile(const char *path)
{
    PRINTF_DBG("#--------start StreamFile--------#\n");

    struct stat info;
    if (!path) { errno = EINVAL; return SIZE_MAX; }

    if (stat(path, &info) != 0) return SIZE_MAX;

    if (info.st_size < 0 || (uintmax_t)info.st_size > SIZE_MAX - 1) 
    {
        errno = EOVERFLOW; return SIZE_MAX;
    }

    PRINTF_DBG("#--------end StreamFile--------#\n");

    return (size_t)info.st_size;
}

int OpenReadFile(const char *path)
{
    PRINTF_DBG("#--------start OpenReadFile--------#\n");

    if (!path) { errno = EINVAL; return -1; }

    PRINTF_DBG("#--------end OpenReadFile--------#\n");

    return open(path, O_RDONLY);
}

int OpenWriteFile(const char *path)
{
    PRINTF_DBG("#--------start OpenWriteFile--------#\n");

    if (!path) { errno = EINVAL; return -1; }

    PRINTF_DBG("#--------end OpenWriteFile--------#\n");

    return open(path, O_WRONLY | O_CREAT | O_TRUNC);
}

// Как и исходная функция, забирает владение fd и закрывает его.
// len — верхняя граница читаемых байтов. Короткий файл допустим.

char *ReadFile(size_t len, int fd)
{
    PRINTF_DBG("#--------start ReadFile--------#\n");

    if (fd < 0) { errno = EBADF; return NULL; }

    if (len == SIZE_MAX) { close(fd); errno = EOVERFLOW; return NULL; }

    char *data = (char *)malloc(len + 1);
    if (data == NULL) { int saved = errno; close(fd); errno = saved; return NULL; }

    size_t used = 0;

    while (used < len) 
    {
        size_t count = len - used;

        if (count > (size_t) SSIZE_MAX) 
            count = (size_t)SSIZE_MAX;

        ssize_t got = read(fd, data + used, count);

        if (got < 0) 
        {
            if (errno == EINTR) continue;
            int saved = errno; free(data); close(fd); errno = saved; return NULL;
        }

        if (got == 0) break;
        used += (size_t)got;
    }

    data[used] = '\0';

    if (close(fd) != 0) { int saved = errno; free(data); errno = saved; return NULL; }

    PRINTF_DBG("#--------end ReadFile--------#\n");

    return data;
}