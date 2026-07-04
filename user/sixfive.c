#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: sixfive <filename>\n");
        return 1;
    }
    int fd = open(argv[1], 0);
    int num = 0;
    char buf;
    bool isnum = true;
    while (read(fd, &buf, 1) > 0) {
        if (strchr(" -\r\t\n./,", buf)) {
            if ((num % 5 == 0 || num % 6 == 0) && isnum) {
                printf("%d\n", num);
            }
            num = 0;
            isnum = true;
            continue;
        }
        if (buf >= '0' && buf <= '9') {
            num = num * 10 + buf - '0';
        } else {
            isnum = false;
        }
    }
    close(fd);
    return 0;
}
