#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main() {
    int p1[2];
    int p2[2];
    pipe(p1);
    pipe(p2);
    if (fork() == 0) {
        char ch;
        read(p1[0], &ch, 1);
        printf("Child: received ping\n");
        printf("Child: sending pong\n");
        write(p2[1], &ch, 1);
        close(p1[0]);
        close(p2[1]);
    } else {
        printf("Parent: sending ping\n");
        write(p1[1], "1", 1);
        char ch;
        read(p2[0], &ch, 1);
        printf("Parent: received pong\n");
        close(p1[1]);
        close(p2[0]);
        wait(0);
    }
    return 0;
}