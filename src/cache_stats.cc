#include "cache_stats.h"

cache_stats operator-(cache_stats lhs, cache_stats rhs)
{
  cache_stats result;
  // Snapshot gauges (pending/size/peak/configuration) retain the latest value.
  result.eviction = lhs.eviction;
  result.eviction.evictions = lhs.eviction.evictions - rhs.eviction.evictions;
  result.eviction.prefetch_evictions = lhs.eviction.prefetch_evictions - rhs.eviction.prefetch_evictions;
  result.eviction.demand_accesses = lhs.eviction.demand_accesses - rhs.eviction.demand_accesses;
  result.eviction.demand_misses = lhs.eviction.demand_misses - rhs.eviction.demand_misses;
  result.eviction.reused_evictions = lhs.eviction.reused_evictions - rhs.eviction.reused_evictions;
  result.eviction.reused_prefetch_evictions = lhs.eviction.reused_prefetch_evictions - rhs.eviction.reused_prefetch_evictions;
  result.eviction.reused_evictions_on_miss = lhs.eviction.reused_evictions_on_miss - rhs.eviction.reused_evictions_on_miss;
  result.eviction.reused_prefetch_evictions_on_miss = lhs.eviction.reused_prefetch_evictions_on_miss - rhs.eviction.reused_prefetch_evictions_on_miss;
  result.eviction.reuse_miss_events = lhs.eviction.reuse_miss_events - rhs.eviction.reuse_miss_events;
  result.eviction.reuse_miss_events_after_prefetch = lhs.eviction.reuse_miss_events_after_prefetch - rhs.eviction.reuse_miss_events_after_prefetch;
  result.eviction.reuse_mshr_merge_events = lhs.eviction.reuse_mshr_merge_events - rhs.eviction.reuse_mshr_merge_events;
  result.eviction.dropped_evictions = lhs.eviction.dropped_evictions - rhs.eviction.dropped_evictions;
  result.eviction.dropped_prefetch_evictions = lhs.eviction.dropped_prefetch_evictions - rhs.eviction.dropped_prefetch_evictions;
  result.eviction.reuse_delay_cycles_sum = lhs.eviction.reuse_delay_cycles_sum - rhs.eviction.reuse_delay_cycles_sum;
  result.eviction.prefetch_reuse_delay_cycles_sum = lhs.eviction.prefetch_reuse_delay_cycles_sum - rhs.eviction.prefetch_reuse_delay_cycles_sum;

  result.victim.lines = lhs.victim.lines;
  result.victim.insertions = lhs.victim.insertions - rhs.victim.insertions;
  result.victim.hits = lhs.victim.hits - rhs.victim.hits;
  result.victim.fifo_evictions = lhs.victim.fifo_evictions - rhs.victim.fifo_evictions;
  result.victim.dirty_writebacks = lhs.victim.dirty_writebacks - rhs.victim.dirty_writebacks;

  result.pf_requested = lhs.pf_requested - rhs.pf_requested;
  result.pf_issued = lhs.pf_issued - rhs.pf_issued;
  result.pf_useful = lhs.pf_useful - rhs.pf_useful;
  result.pf_useless = lhs.pf_useless - rhs.pf_useless;
  result.pf_fill = lhs.pf_fill - rhs.pf_fill;
  result.pb_size = lhs.pb_size;
  result.pb_fills = lhs.pb_fills - rhs.pb_fills;
  result.pb_hits = lhs.pb_hits - rhs.pb_hits;
  result.pb_demand_hits = lhs.pb_demand_hits - rhs.pb_demand_hits;
  result.pb_evictions = lhs.pb_evictions - rhs.pb_evictions;
  result.pb_occupancy = lhs.pb_occupancy;
  result.pb_occupancy_max = lhs.pb_occupancy_max;
  result.pb_occupancy_sum = lhs.pb_occupancy_sum - rhs.pb_occupancy_sum;
  result.pb_occupancy_samples = lhs.pb_occupancy_samples - rhs.pb_occupancy_samples;
  result.pb_window = lhs.pb_window;
  result.pb_sigma = lhs.pb_sigma;
  result.pb_spec_attempts = lhs.pb_spec_attempts - rhs.pb_spec_attempts;
  result.pb_spec_installs = lhs.pb_spec_installs - rhs.pb_spec_installs;

  result.hits = lhs.hits - rhs.hits;
  result.misses = lhs.misses - rhs.misses;

  result.total_miss_latency_cycles = lhs.total_miss_latency_cycles - rhs.total_miss_latency_cycles;
  return result;
}
