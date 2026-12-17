#ifndef CACHE_STATS_H
#define CACHE_STATS_H

#include <cstdint>
#include <string>
#include <type_traits>
#include <utility>

#include "channel.h"
#include "event_counter.h"
#include "eviction_stats.h"

struct victim_cache_stats {
  uint64_t lines = 0;
  uint64_t insertions = 0;
  uint64_t hits = 0;
  uint64_t fifo_evictions = 0;
  uint64_t dirty_writebacks = 0;
};

struct cache_stats {
  std::string name;
  champsim::eviction_stats eviction;
  victim_cache_stats victim;
  // prefetch stats
  uint64_t pf_requested = 0;
  uint64_t pf_issued = 0;
  uint64_t pf_useful = 0;
  uint64_t pf_useless = 0;
  uint64_t pf_fill = 0;
  uint64_t pb_size = 0;
  uint64_t pb_fills = 0;
  uint64_t pb_hits = 0;
  uint64_t pb_demand_hits = 0;
  uint64_t pb_evictions = 0;
  uint64_t pb_occupancy = 0;
  uint64_t pb_occupancy_max = 0;
  uint64_t pb_occupancy_sum = 0;
  uint64_t pb_occupancy_samples = 0;
  uint64_t pb_window = 0;
  double pb_sigma = 0;
  uint64_t pb_spec_attempts = 0;
  uint64_t pb_spec_installs = 0;

  champsim::stats::event_counter<std::pair<access_type, std::remove_cv_t<decltype(NUM_CPUS)>>> hits = {};
  champsim::stats::event_counter<std::pair<access_type, std::remove_cv_t<decltype(NUM_CPUS)>>> misses = {};
  champsim::stats::event_counter<std::pair<access_type, std::remove_cv_t<decltype(NUM_CPUS)>>> mshr_merge = {};
  champsim::stats::event_counter<std::pair<access_type, std::remove_cv_t<decltype(NUM_CPUS)>>> mshr_return = {};

  long total_miss_latency_cycles{};
};

cache_stats operator-(cache_stats lhs, cache_stats rhs);

#endif
