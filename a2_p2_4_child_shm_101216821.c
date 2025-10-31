/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "shared.h"

int main(void) {
    int shmid = shmget(SHM_KEY, sizeof(struct shared_data), 0666);
    if (shmid < 0) {
        perror("shmget");
        return 1;
    }

    struct shared_data *sh = (struct shared_data *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) {
        perror("shmat");
        return 1;
    }

    /* Wait for parent to start */
    while (sh->counter <= 100) {
        usleep(50000);
    }

    while (sh->counter <= 500) {
        printf("[child ] sees counter=%d (multiple=%d)\n", sh->counter, sh->multiple);
        usleep(150000);
    }

    printf("[child ] counter > 500, exiting.\n");
    shmdt(sh);
    return 0;
}

