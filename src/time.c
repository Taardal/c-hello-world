#include "time.h"
#include "numbers.h"

#include <_time.h>
#include <assert.h>

Time time_now() {
    Time time = {};

#ifdef TIME_MONOTONIC
    if (timespec_get(&ts, TIME_MONOTONIC) == TIME_MONOTONIC) {
        return time;
    }
#elif defined(__APPLE__) || defined(CLOCK_MONOTONIC)
    if (clock_gettime(CLOCK_MONOTONIC, &time) == 0) {
        return time;
    }
#else
    #error "Monotonic time is required"
#endif
    return time;
}

i64 time_now_ns() {
    Time time = time_now();
    return (i64) time.tv_sec * NS_PER_SEC + (i64) time.tv_nsec;
}

i64 time_ns(Time* time) {
    assert(time);
    return (i64) time->tv_sec * NS_PER_SEC + (i64) time->tv_nsec;
}
