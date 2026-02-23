#ifndef SOFT_TIMER_H
#define SOFT_TIMER_H

#include <pthread.h>

/**
 * Timer callback function type
 * @param context User data pointer passed to the callback
 * @return 0 to continue, non-zero to stop timer
 */
typedef int (*soft_timer_callback_t)(void *context);

/**
 * Soft timer structure - opaque to user
 */
typedef struct soft_timer {
    pthread_t thread_id;
    unsigned int interval_ms;
    soft_timer_callback_t callback;
    void *context;
    int running;
} soft_timer_t;

/**
 * Create and start a soft timer
 * @param interval_ms Timer interval in milliseconds
 * @param callback Function called on each tick
 * @param context User data pointer (passed to callback)
 * @return Pointer to timer structure, or NULL on error
 */
soft_timer_t *soft_timer_create(unsigned int interval_ms, 
                                 soft_timer_callback_t callback, 
                                 void *context);

/**
 * Stop and destroy a soft timer
 * @param timer Timer pointer
 */
void soft_timer_destroy(soft_timer_t *timer);

/**
 * Check if timer is running
 * @param timer Timer pointer
 * @return 1 if running, 0 if stopped
 */
int soft_timer_is_running(soft_timer_t *timer);

#endif // SOFT_TIMER_H
