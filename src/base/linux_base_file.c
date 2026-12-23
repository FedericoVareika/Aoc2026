
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

String8 read_entire_file(Arena *arena, char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        // handle error
        return (String8){0};
    }

    struct stat stat_;
    if (stat(filename, &stat_) == -1) {
        // handle error
        close(fd);
        return (String8){0};
    }

    assert(sizeof(stat_.st_size) == sizeof(u64));

    String8 result = {0};
    result.size = stat_.st_size;
    result.str = push_size(arena, result.size);
    u64 bytes_read = read(fd, result.str, result.size);
    if (bytes_read != result.size) {
        // TODO(fede): handle error, currently leaking into the arena memory. 
        close(fd);
        return (String8){0};
    }

    close(fd);
    return result;
}

bool write_entire_file(char *filename, String8 content) {
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, S_IRWXU);
    if (fd == -1) {
        // handle error
        return false;
    }

    u64 bytes_written = write(fd, content.str, content.size);
    if (bytes_written != content.size) {
        // handle error
        return false;
    }

    close(fd);

    return true;
}
