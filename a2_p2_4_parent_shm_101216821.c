/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include "shared.h"

int main(void) {
    int shmid = shmget(SHM_KEY, sizeof(struct shared_data), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        return 1;
    }

    struct shared_data *sh = (struct shared_data *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) {
        perror("shmat");
        return 1;
    }

    /* init shared values */
    sh->multiple = 3;
    sh->counter  = 0;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execl("./a2_p2_4_child_shm", "a2_p2_4_child_shm", (char *)NULL);
        perror("execl");
        return 1;
    } else {
        /* parent loop */
        while (sh->counter <= 500) {
            if (sh->counter % sh->multiple == 0) {
                printf("[parent] %d is a multiple of %d\n", sh->counter, sh->multiple);
            }
            sh->counter++;
            usleep(100000);
        }
        printf("[parent] counter > 500, exiting.\n");
        shmdt(sh);
    }
    return 0;
}
