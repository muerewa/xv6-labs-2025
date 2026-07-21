#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char*
fmtname(char *path)
{
    static char buf[DIRSIZ+1];
    char *p;

    // Find first character after last slash.
    for(p=path+strlen(path); p >= path && *p != '/'; p--)
        ;
    p++;

    // Return blank-padded name.
    if(strlen(p) >= DIRSIZ)
        return p;
    memmove(buf, p, strlen(p));
    memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
    buf[sizeof(buf)-1] = '\0';
    return buf;
}

void find(char *path, char *filename, char **argv) {
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if ((fd = open(path, O_RDONLY)) < 0) {
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }

    switch (st.type) {
        case T_DEVICE:
        case T_FILE:
            break;

        case T_DIR:
            if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
                printf("find: path too long\n");
                break;
            }
            strcpy(buf, path);
            p = buf+strlen(buf);
            *p++ = '/';

            while(read(fd, &de, sizeof(de)) == sizeof(de)){
                if(de.inum == 0)
                    continue;

                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;

                if(stat(buf, &st) < 0){
                    printf("find: cannot stat %s\n", buf);
                    continue;
                }

                if (strcmp(de.name, filename) == 0) {
                    if (argv[3] != 0 && strcmp(argv[3], "-exec") == 0) {

                        char *exec_argv[32];
                        int i = 0;

                        for (int j = 4; argv[j] != 0; j++) {
                            exec_argv[i++] = argv[j];
                        }

                        exec_argv[i++] = buf;
                        exec_argv[i] = 0;

                        if (fork() == 0) {
                            exec(exec_argv[0], exec_argv);
                            printf("find: exec failed\n");
                            exit(1);
                        } else {
                            wait(0);
                        }
                    } else {
                        printf("%s\n", buf);
                    }
                }

                if (st.type == T_DIR && strcmp(de.name, ".") != 0 && strcmp(de.name, "..") != 0) {
                    find(buf, filename, argv);
                }
            }
            break;
    }
    close(fd);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: find <path> <filename>\n");
    }
    char *path = argv[1];
    char *filename = argv[2];
    find(path, filename, argv);
    exit(0);
}