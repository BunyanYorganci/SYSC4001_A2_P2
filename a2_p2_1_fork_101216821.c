/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        int c = 0;
        while (1) {
            printf("[child ] counter = %d\n", c++);
            usleep(200000); /* 0.2 s */
        }
    } else {
        int c = 0;
        while (1) {
            printf("[parent] counter = %d\n", c++);
            usleep(200000);
        }
    }
    return 0;
}
