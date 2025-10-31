/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include "shared.h"

int main(void) {
    int shmid = shmget(SHM_KEY, sizeof(struct shared_data), 0666);
    if (shmid < 0) { perror("shmget"); return 1; }
    struct shared_data *sh = (struct shared_data *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) { perror("shmat"); return 1; }

    int semid = semget(SEM_KEY, 1, 0666);
    if (semid < 0) { perror("semget"); return 1; }

    struct sembuf P = {0, -1, 0};
    struct sembuf V = {0,  1, 0};

    /* wait until parent counter > 100 */
    while (1) {
        if (semop(semid, &P, 1) < 0) { perror("semop P"); break; }
        int counter = sh->counter;
        if (semop(semid, &V, 1) < 0) { perror("semop V"); break; }
        if (counter > 100)
            break;
        usleep(50000);
    }

    while (1) {
        if (semop(semid, &P, 1) < 0) { perror("semop P"); break; }

        if (sh->counter > 500) {
            semop(semid, &V, 1);
            break;
        }

        printf("[child ] sees counter=%d (multiple=%d)\n",
               sh->counter, sh->multiple);

        if (semop(semid, &V, 1) < 0) { perror("semop V"); break; }
        usleep(150000);
    }

    printf("[child ] done (counter > 500)\n");
    shmdt(sh);
    return 0;
}

