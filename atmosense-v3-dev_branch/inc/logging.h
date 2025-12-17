#ifndef _LOGGING_H_
#define _LOGGING_H_

#include <stdio.h>

#define LOG_LEVEL_RELEASE 0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_DEBUG 2
#define LOG_LEVEL_INFO 3

// Set log level for LOG_DEBUG/LOG_INFO. Set to LOG_LEVEL_RELEASE before sending out.
#define SYSTEM_LOG_LEVEL LOG_LEVEL_RELEASE

#if SYSTEM_LOG_LEVEL >= LOG_LEVEL_INFO
#define LOG_INFO(format, ...)                                              \
  do {                                                                     \
    printf("[INFO] [%s:%d %s] " format "\n", __FILE__, __LINE__, __func__, \
           ##__VA_ARGS__);                                                 \
  } while (0)
#else
#define LOG_INFO(format, ...) \
  do {                        \
  } while (0)
#endif

#if SYSTEM_LOG_LEVEL >= LOG_LEVEL_DEBUG
#define LOG_DEBUG(format, ...)                                              \
  do {                                                                      \
    printf("[DEBUG] [%s:%d %s] " format "\n", __FILE__, __LINE__, __func__, \
           ##__VA_ARGS__);                                                  \
  } while (0)
#else
#define LOG_DEBUG(format, ...) \
  do {                         \
  } while (0)
#endif

#if SYSTEM_LOG_LEVEL >= LOG_LEVEL_ERROR
#define LOG_ERROR(format, ...)                                              \
  do {                                                                      \
    printf("[ERROR] [%s:%d %s] " format "\n", __FILE__, __LINE__, __func__, \
           ##__VA_ARGS__);                                                  \
  } while (0)
#else
#define LOG_ERROR(format, ...) \
  do {                         \
  } while (0)
#endif

#endif