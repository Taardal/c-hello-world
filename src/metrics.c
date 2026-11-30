#include "metrics.h"
#include "time.h"

void set_metrics_timeline(GameLoopMetrics* metrics, GameLoopTimeline* timeline) {
    metrics->cycle_duration_ns = time_ns(&timeline->cycle_end_time) - time_ns(&timeline->cycle_begin_time);
    metrics->events_duration_ns = time_ns(&timeline->events_complete_time) - time_ns(&timeline->cycle_begin_time);
    metrics->update_duration_ns = time_ns(&timeline->update_complete_time) - time_ns(&timeline->events_complete_time);
    metrics->render_duration_ns = time_ns(&timeline->render_complete_time) - time_ns(&timeline->update_complete_time);
}

