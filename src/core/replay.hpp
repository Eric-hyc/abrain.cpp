#pragma once
// Offline replay consolidation (M2). C++23, standard library only.
// A key seen at least `min_repeats` times is consolidated into semantic
// memory. Existing semantic entries are never overwritten.
#include <map>
#include <string>
#include <vector>

#include "core/memory_store.hpp"

namespace abrain {

struct ReplayReport {
    std::size_t replayed = 0;
    std::size_t consolidated = 0;
    std::size_t kept_existing = 0;
};

class ReplayConsolidator {
   public:
    explicit ReplayConsolidator(MemoryStore& store, std::size_t min_repeats = 2)
        : store_(store), min_repeats_(min_repeats == 0 ? 1 : min_repeats) {}
    ReplayReport replay(const std::vector<std::string>& episodic_keys) {
        ReplayReport report;
        std::map<std::string, std::size_t> counts;
        for (const auto& key : episodic_keys) {
            ++report.replayed;
            if (store_.read(MemoryKind::Episodic, key).has_value()) ++counts[key];
        }
        for (const auto& [key, count] : counts) {
            if (count < min_repeats_) continue;
            if (store_.read(MemoryKind::Semantic, key).has_value()) {
                ++report.kept_existing;
            } else {
                auto ep = store_.read(MemoryKind::Episodic, key).value();
                store_.write(key, MemoryKind::Semantic, ep.value, ep.tick);
                ++report.consolidated;
            }
        }
        return report;
    }
   private:
    MemoryStore& store_;
    std::size_t min_repeats_;
};

}  // namespace abrain
