#ifndef TIME_H
#define TIME_H

#include "numbers.h"

#include <assert.h>
#include <time.h>

typedef struct timespec Time;

static constexpr i64 NS_PER_SEC = 1'000'000'000;

/**
 * @brief Get the current time.
 *
 * The clock is monotonic which means it only moves forward. 
 * The returned time is NOT time since 1-1-1970.
 *
 * @returns The current time (monotonic).
 */
Time time_now();

/**
 * @brief Get the current time in nanoseconds.
 *
 * @returns The current time in nanoseconds (monotonic).
 */
i64 time_now_ns();

/**
 * @brief Get a time as nanoseconds.
 *
 * @param[in] time The time to convert to nanoseconds.
 *
 * @returns The given time as nanoseconds.
 */
i64 time_ns(Time* time);

#endif
