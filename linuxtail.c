#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        write(STDERR_FILENO, "Usage: ./linuxtail N filepath\n", 31);
        return 1;
    }

    // Lấy số byte cần đọc 👎
    off_t N = atoll(argv[1]);
    char *filepath = argv[2];

    // Mở file
    int fd = open(filepath, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Lấy kích thước file
    off_t filesize = lseek(fd, 0, SEEK_END);
    if (filesize < 0) {
        perror("lseek");
        close(fd);
        return 1;
    }

    // Nếu N lớn hơn kích thước file → đọc từ đầu file
    off_t offset = (N < filesize) ? filesize - N : 0;

    // Di chuyển đến vị trí cần đọc
    if (lseek(fd, offset, SEEK_SET) < 0) {
        perror("lseek");
        close(fd);
        return 1;
    }

    // Buffer đọc file
    char buffer[4096];
    ssize_t bytesRead;

    // Đọc từ vị trí đó đến hết file và ghi ra stdout
    while ((bytesRead = read(fd, buffer, sizeof(buffer))) > 0) {
        write(STDOUT_FILENO, buffer, bytesRead);
    }

    if (bytesRead < 0) {
        perror("read");
    }

    close(fd);
    return 0;
}
