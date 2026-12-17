// Passive, per-cache monitoring of eviction episodes and subsequent demand use.
#ifndef CHAMPSIM_EVICTION_MONITOR_H
#define CHAMPSIM_EVICTION_MONITOR_H

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <list>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "eviction_stats.h"

namespace champsim
{
class eviction_monitor
{
  struct pending {
    uint64_t count = 0, prefetch_count = 0;
    long double cycle_sum = 0, prefetch_cycle_sum = 0;
    std::list<uint64_t>::iterator order;
  };
  std::unordered_map<uint64_t, pending> waiting;
  std::list<uint64_t> insertion_order;
  std::size_t capacity;
  std::ofstream trace;
  uint64_t sequence = 0;
  bool sealed = false;

public:
  explicit eviction_monitor(std::size_t max_lines) : capacity(max_lines) {}
  eviction_monitor(const eviction_monitor&) = delete;
  eviction_monitor& operator=(const eviction_monitor&) = delete;

  static bool matches_cache(const std::string& name, const std::string& suffix)
  {
    return name == suffix
           || (name.size() > suffix.size() && name.compare(name.size() - suffix.size(), suffix.size(), suffix) == 0
               && name[name.size() - suffix.size() - 1] == '_');
  }
  static bool data_cache(const std::string& name) { return matches_cache(name, "L1D") || matches_cache(name, "L2C") || matches_cache(name, "LLC"); }

  void open_trace(const std::string& directory, const std::string& cache_name, unsigned phase)
  {
    std::filesystem::create_directories(directory);
    std::string safe = cache_name;
    for (auto& c : safe)
      if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-')
        c = '_';
    const auto path = std::filesystem::path(directory) / (safe + ".phase" + std::to_string(phase) + ".tsv");
    // Never silently overwrite an earlier experiment.
    if (std::filesystem::exists(path))
      throw std::runtime_error("Eviction trace already exists: " + path.string());
    trace.exceptions(std::ios::failbit | std::ios::badbit);
    trace.open(path);
    trace << "# champsim-eviction-v1\n# cache=" << cache_name << "\n# D seq cycle block hit merged\n# E seq cycle victim cause other_resident_blocks\n";
  }

  bool tracing() const { return trace.is_open() && !sealed; }

  void evict(uint64_t line, uint64_t cycle, bool by_prefetch, eviction_stats& s, const std::vector<uint64_t>& other_residents = {})
  {
    ++s.evictions;
    s.prefetch_evictions += by_prefetch;
    if (tracing()) {
      trace << "E\t" << sequence++ << '\t' << cycle << '\t' << line << '\t' << (by_prefetch ? "P" : "O") << '\t';
      for (std::size_t i = 0; i < other_residents.size(); ++i) {
        if (i)
          trace << ',';
        trace << other_residents[i];
      }
      trace << '\n';
    }
    auto found = waiting.find(line);
    if (found == waiting.end()) {
      if (capacity && waiting.size() >= capacity) {
        auto oldest = waiting.find(insertion_order.front());
        s.dropped_evictions += oldest->second.count;
        s.dropped_prefetch_evictions += oldest->second.prefetch_count;
        s.pending_evictions -= oldest->second.count;
        s.pending_prefetch_evictions -= oldest->second.prefetch_count;
        waiting.erase(oldest);
        insertion_order.pop_front();
      }
      insertion_order.push_back(line);
      pending entry;
      entry.order = std::prev(insertion_order.end());
      found = waiting.emplace(line, entry).first;
    }
    auto& entry = found->second;
    ++entry.count;
    entry.cycle_sum += static_cast<long double>(cycle);
    if (by_prefetch) {
      ++entry.prefetch_count;
      entry.prefetch_cycle_sum += static_cast<long double>(cycle);
    }
    ++s.pending_evictions;
    s.pending_prefetch_evictions += by_prefetch;
    s.tracked_lines = waiting.size();
    s.peak_tracked_lines = std::max(s.peak_tracked_lines, s.tracked_lines);
  }

  // Call once per accepted DATA demand: never for retries, writebacks or prefetches.
  void demand(uint64_t line, uint64_t cycle, bool hit, bool merged, eviction_stats& s)
  {
    ++s.demand_accesses;
    s.demand_misses += !hit;
    if (tracing())
      trace << "D\t" << sequence++ << '\t' << cycle << '\t' << line << '\t' << hit << '\t' << merged << '\n';
    auto found = waiting.find(line);
    if (found == waiting.end())
      return;
    const auto& entry = found->second;
    s.reused_evictions += entry.count;
    s.reused_prefetch_evictions += entry.prefetch_count;
    s.reuse_delay_cycles_sum += static_cast<long double>(cycle) * entry.count - entry.cycle_sum;
    s.prefetch_reuse_delay_cycles_sum += static_cast<long double>(cycle) * entry.prefetch_count - entry.prefetch_cycle_sum;
    if (!hit) {
      s.reused_evictions_on_miss += entry.count;
      s.reused_prefetch_evictions_on_miss += entry.prefetch_count;
      ++s.reuse_miss_events;
      s.reuse_miss_events_after_prefetch += (entry.prefetch_count != 0);
      s.reuse_mshr_merge_events += merged;
    }
    s.pending_evictions -= entry.count;
    s.pending_prefetch_evictions -= entry.prefetch_count;
    insertion_order.erase(entry.order);
    waiting.erase(found);
    s.tracked_lines = waiting.size();
  }

  void finish()
  {
    if (tracing()) {
      trace << "# end events=" << sequence << '\n';
      trace.flush();
      sealed = true;
    }
  }
};
} // namespace champsim
#endif
