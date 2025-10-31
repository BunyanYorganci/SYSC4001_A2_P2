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
        execl("./a2_p2_2_child", "a2_p2_2_child", (char *)NULL);
        perror("execl");
        return 1;
    } else {
        int cycle = 0;
        int value = 0;
        while (1) {
            if (value % 3 == 0) {
                printf("[parent] cycle %d – %d is a multiple of 3\n", cycle, value);
            } else {
                printf("[parent] cycle %d\n", cycle);
            }
            value++;
            cycle++;
            usleep(200000);
        }
    }
    return 0;
}

