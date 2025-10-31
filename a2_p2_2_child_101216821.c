/*
 * Bunyan Yorganci 101216821
 */
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int cycle = 0;
    int value = 0;
    while (1) {
        if (value % 3 == 0) {
            printf("[child ] cycle %d – %d is a multiple of 3\n", cycle, value);
        } else {
            printf("[child ] cycle %d\n", cycle);
        }
        value--;
        cycle++;
        usleep(250000);
    }
    return 0;
}
