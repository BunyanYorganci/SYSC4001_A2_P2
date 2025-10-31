/*
 * Bunyan Yorganci 101216821
 */
#ifndef SHARED_H
#define SHARED_H

#define SHM_KEY 0x1234
#define SEM_KEY 0x5678

struct shared_data {
    int multiple;   /* which multiple to print, e.g. 3 */
    int counter;    /* parent counter */
};

#endif /* SHARED_H */

