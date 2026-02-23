#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#include "soft_timer.h"

/**
 * Timer thread function
 */
static void *timer_thread_func(void *arg)
{
    soft_timer_t *timer = (soft_timer_t *)arg;
    int result = 0;

    printf("[TIMER] Thread started with %u ms interval\n", timer->interval_ms);

    while (timer->running) {
        // Sleep for the specified interval
        usleep(timer->interval_ms * 1000);

        // Check if still running (in case stop was called)
        if (!timer->running) {
            break;
        }

        // Call the callback
        if (timer->callback != NULL) {
            result = timer->callback(timer->context);
            if (result != 0) {
                printf("[TIMER] Callback returned %d, stopping timer\n", result);
                break;
            }
        }
    }

    timer->running = 0;
    printf("[TIMER] Thread exiting\n");
    return NULL;
}

/**
 * Create and start a soft timer
 */
soft_timer_t *soft_timer_create(unsigned int interval_ms,
                                 soft_timer_callback_t callback,
                                 void *context)
{
    soft_timer_t *timer = NULL;
    pthread_attr_t attr;
    int ret;

    // Validate inputs
    if (interval_ms == 0) {
        fprintf(stderr, "Error: interval_ms must be > 0\n");
        return NULL;
    }

    if (callback == NULL) {
        fprintf(stderr, "Error: callback cannot be NULL\n");
        return NULL;
    }

    // Allocate timer structure
    timer = (soft_timer_t *)malloc(sizeof(soft_timer_t));
    if (timer == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for timer\n");
        return NULL;
    }

    // Initialize timer
    timer->interval_ms = interval_ms;
    timer->callback = callback;
    timer->context = context;
    timer->running = 1;

    // Create thread
    ret = pthread_attr_init(&attr);
    if (ret != 0) {
        fprintf(stderr, "Error: pthread_attr_init failed\n");
        free(timer);
        return NULL;
    }

    ret = pthread_create(&timer->thread_id, &attr, timer_thread_func, timer);
    pthread_attr_destroy(&attr);

    if (ret != 0) {
        fprintf(stderr, "Error: pthread_create failed\n");
        free(timer);
        return NULL;
    }

    printf("[TIMER] Soft timer created and started\n");
    return timer;
}

/**
 * Stop and destroy a soft timer
 */
void soft_timer_destroy(soft_timer_t *timer)
{
    if (timer == NULL) {
        fprintf(stderr, "Error: timer is NULL\n");
        return;
    }

    if (!timer->running) {
        fprintf(stderr, "Error: timer is not running\n");
        free(timer);
        return;
    }

    // Signal thread to stop
    timer->running = 0;

    // Wait for thread to finish
    if (pthread_join(timer->thread_id, NULL) != 0) {
        fprintf(stderr, "Error: pthread_join failed\n");
    }

    printf("[TIMER] Soft timer destroyed\n");
    free(timer);
}

/**
 * Check if timer is running
 */
int soft_timer_is_running(soft_timer_t *timer)
{
    if (timer == NULL) {
        return 0;
    }

    return timer->running;
}
