#ifndef HAL_LOG_H
#define HAL_LOG_H

#include <stdio.h>
#include <stdint.h>

typedef enum
{
    LOG_LEVEL_UPDATE_FIRMWARE,
    LOG_LEVEL_ERROR,  /* Parameter && msg error, Process execution error */
    LOG_LEVEL_WARN ,  /* illegal msg && operation, runicast transmitting, search table failed */
    LOG_LEVEL_INFO ,  /* recv msg, result action, status ... */
    LOG_LEVEL_DEBUG,  /* Specific data information, detail performance */
    LOG_LEVEL_DEBUG_NET, /* Network information */
}log_level_e;

extern log_level_e log_level;

void log_init(uint8_t *data);

#ifdef		OPEN_PRINT_DEBUG
#define		PRINT_DEBUG(...)		printf(__VA_ARGS__)
#else
#define		PRINT_DEBUG(...)		
#endif

#ifdef		OPEN_WARN_DEBUG
#define		PRINT_WARN(...)		printf(__VA_ARGS__)
#else
#define		PRINT_WARN(...)		
#endif


#define LOG(LEVEL,...)                          \
        do                                      \
        {                                       \
            if (log_level >= LOG_LEVEL_##LEVEL) \
                printf(__VA_ARGS__);            \
        }                                       \
        while (0)

#endif


