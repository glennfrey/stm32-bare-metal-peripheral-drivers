#ifndef DRIVER_TYPES_H
#define DRIVER_TYPES_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    DRIVER_OK = 0,
    DRIVER_INVALID_ARGUMENT = -1,
    DRIVER_TIMEOUT = -2,
    DRIVER_IO_ERROR = -3
} driver_status_t;

#define DRIVER_DEFAULT_TIMEOUT 1000000u

#endif
