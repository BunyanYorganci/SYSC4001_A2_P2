/*
 * SYSC4001 - Assignment 2 - Part 2 (3/5) - child that stops at -500
 */
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int cycle = 0;
    int value = 0;
    while (value >= -500) {
        if (value % 3 == 0) {
            printf("[child ] cycle %d – %d is a multiple of 3\n", cycle, value);
        } else {
            printf("[child ] cycle %d\n", cycle);
        }
        value--;
        cycle++;
        usleep(200000);
    }
    printf("[child ] reached %d, exiting.\n", value);
    return 0;
}
