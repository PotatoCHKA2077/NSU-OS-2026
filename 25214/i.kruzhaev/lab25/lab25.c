#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#define MSGSIZE 40


int main() {
    int fildes[2];
    pid_t pid;

    if (pipe(fildes) == -1) {
        perror("Pipe open failed");
        return 1;
    }

    if ((pid = fork()) > 0) {
        close(fildes[0]);

        char msg_out[MSGSIZE] = "Text in lower and UPPER reGIstOR\n";

        size_t written = 0;
        while (written < MSGSIZE) {
            ssize_t w = write(fildes[1], msg_out + written, MSGSIZE - written);
            if (w == -1) {
                if (errno == EINTR) {
                    continue;
                }

                perror("Write operation failed");
                return 3;
            }
            if (w == 0) {
                fprintf(stderr, "Write return 0\n");
                return 4;
            }
            written += w;
        }

        close(fildes[1]);
    } else if (pid == 0) {
        close(fildes[1]);
        char msg_in[MSGSIZE];

        size_t readed = 0;
        while (readed < MSGSIZE) {
            ssize_t r = read(fildes[0], msg_in + readed, MSGSIZE - readed);
            if (r == -1) {
                if (errno == EINTR) {
                    continue;
                }
                
                perror("Read operation falied");
                return 4;
            }
            if (r == 0) {
                fprintf(stderr, "Unexpected EOF\n");
                return 4;
            }
            readed += r;
        }

        for (int i = 0; i < readed && msg_in[i] != '\0'; i++) {
            printf("%c", toupper(msg_in[i]));
        }

        close(fildes[0]);
    } else {
        perror("Fork failed");
        return 2;
    }

    return 0;
}