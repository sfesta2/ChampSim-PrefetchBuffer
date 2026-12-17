// Diagnostic instrumentation; it does not change simulated cache behavior.
#ifndef CHAMPSIM_EVICTION_STATS_H
#define CHAMPSIM_EVICTION_STATS_H
#include <cstdint>

namespace champsim
{
struct eviction_stats {
  bool enabled = false;
  uint64_t max_tracked_lines = 0;
  uint64_t evictions = 0, prefetch_evictions = 0;
  uint64_t demand_accesses = 0, demand_misses = 0;
  uint64_t reused_evictions = 0, reused_prefetch_evictions = 0;
  uint64_t reused_evictions_on_miss = 0, reused_prefetch_evictions_on_miss = 0;
  uint64_t reuse_miss_events = 0, reuse_miss_events_after_prefetch = 0, reuse_mshr_merge_events = 0;
  uint64_t pending_evictions = 0, pending_prefetch_evictions = 0;
  uint64_t dropped_evictions = 0, dropped_prefetch_evictions = 0;
  uint64_t tracked_lines = 0, peak_tracked_lines = 0;
  long double reuse_delay_cycles_sum = 0, prefetch_reuse_delay_cycles_sum = 0;
};
} // namespace champsim
#endif
