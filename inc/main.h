#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#include "aes.h"
#include "soft_timer.h"

typedef struct {
    char *n;
    pthread_mutex_t m;
}fileH;

typedef struct {
    int cnt;
    soft_timer_t *timer1;
    soft_timer_t *timer2;
    fileH fh;
}global_var;

// Thread function
void* thread_1(void* arg);
