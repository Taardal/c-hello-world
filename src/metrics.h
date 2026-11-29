#ifndef METRIC_H
#define METRIC_H

#include "numbers.h"
#include "time.h"

typedef struct {
    i64 cycle_duration_ns;
    i64 events_duration_ns;
    i64 update_duration_ns;
    i64 render_duration_ns;

    f64 updates_per_second;
    f64 update_timestep_ns;

    f64 frames_per_second;
} GameLoopMetrics;

typedef struct {
    Time cycle_begin_time;
    Time events_complete_time;
    Time update_complete_time;
    Time render_complete_time;
    Time cycle_end_time;
} GameLoopTimeline;

/**
 * @brief Update metrics by applying a timeline.
 *
 * @param[out] metrics The metrics to apply the timeline to.
 * @param[in] timeline The timeline to apply to the metrics.
 */
void set_metrics_timeline(GameLoopMetrics* metrics, GameLoopTimeline* timeline);

#endif
