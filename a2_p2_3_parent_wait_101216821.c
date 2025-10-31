/*
 * Bunyan Yorganci
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execl("./a2_p2_3_child_limit", "a2_p2_3_child_limit", (char *)NULL);
        perror("execl");
        return 1;
    } else {
        int status;
        pid_t w = wait(&status);
        printf("[parent] child %d terminated, status=%d. Parent exiting.\n",
               (int)w, status);
    }
    return 0;
}

