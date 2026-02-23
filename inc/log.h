#ifndef LOG_H
#define LOG_H

#include <time.h>

#define JSON_EDITOR_DEBUG                   1

/**
 * Get current timestamp as a string
 * @param buf Buffer to store timestamp
 * @param size Size of buffer
 */
void get_timestamp(char *buf, size_t size);

#define LOG_FORMAT(lvl, fmt, ...)                                               \
    do {                                                                        \
        printf("[%s] [%s] " fmt, lvl, LOG_MODULE, ##__VA_ARGS__);               \
    } while(0)

#define LOG_ERROR(fmt, ...)                 LOG_FORMAT ("[ERROR]", fmt "\n", ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)                  LOG_FORMAT ("[WARN]", fmt "\n", ##__VA_ARGS__)
#define LOG_DEBUG(fmt, ...)                 LOG_FORMAT ("[DEBUG]", fmt "\n", ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)                  LOG_FORMAT ("[INFO]", fmt "\n", ##__VA_ARGS__)
#define LOG_TRACE(fmt, ...)                 LOG_FORMAT ("[TRACE]", fmt "\n", ##__VA_ARGS__)
#endif // LOG_H