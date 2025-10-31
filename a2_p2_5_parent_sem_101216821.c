/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include "shared.h"

/* Some systems need this union for semctl() */
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main(void) {
    int shmid = shmget(SHM_KEY, sizeof(struct shared_data), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); return 1; }
    struct shared_data *sh = (struct shared_data *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) { perror("shmat"); return 1; }

    /* create semaphore */
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget"); return 1; }

    union semun arg;
    arg.val = 1; /* binary semaphore = 1 */
    if (semctl(semid, 0, SETVAL, arg) < 0) {
        perror("semctl");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        execl("./a2_p2_5_child_sem", "a2_p2_5_child_sem", (char *)NULL);
        perror("execl");
        return 1;
    } else {
        struct sembuf P = {0, -1, 0};
        struct sembuf V = {0,  1, 0};

        /* init shared */
        sh->multiple = 3;
        sh->counter  = 0;

        while (1) {
            /* lock */
            if (semop(semid, &P, 1) < 0) { perror("semop P"); break; }

            if (sh->counter > 500) {
                /* unlock and break */
                semop(semid, &V, 1);
                break;
            }

            if (sh->counter % sh->multiple == 0) {
                printf("[parent] %d is a multiple of %d\n", sh->counter, sh->multiple);
            }
            sh->counter++;

            /* unlock */
            if (semop(semid, &V, 1) < 0) { perror("semop V"); break; }

            usleep(100000);
        }

        printf("[parent] done (counter > 500)\n");
        shmdt(sh);
    }
    return 0;
}
