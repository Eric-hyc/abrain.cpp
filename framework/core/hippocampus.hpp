#pragma once
// Hippocampal sleep replay (brain refactor). C++23, standard library only.
// Replay is NOT a mechanical copy: it happens only during sleep, in
// forward + reverse order (sharp-wave-ripple-like bursts), strengthens
// traces that recur, and consolidates into semantic memory without
// overwriting existing entries.
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "core/event_bus.hpp"
#include "core/memory_store.hpp"

namespace abrain {

enum class BrainState { Awake, Asleep };

struct SleepReport {
    std::size_t replayed = 0;
    std::size_t consolidated = 0;
    std::size_t kept_existing = 0;
    std::size_t decayed = 0;
};

class Hippocampus {
   public:
    Hippocampus(EventBus& bus, MemoryStore& store, std::size_t min_repeats = 2)
        : bus_(bus), store_(store), min_repeats_(min_repeats == 0 ? 1 : min_repeats) {}
    void sleep() {
        state_ = BrainState::Asleep;
        bus_.publish("hippocampus", "sleep.enter", {}, "sleep");
    }
    void wake() {
        state_ = BrainState::Awake;
        bus_.publish("hippocampus", "sleep.exit", {}, "sleep");
    }
    [[nodiscard]] BrainState state() const { return state_; }
    SleepReport sleep_replay(const std::vector<std::string>& sequence) {
        SleepReport report;
        if (state_ != BrainState::Asleep) return report;
        std::map<std::string, std::size_t> counts;
        auto play = [&](const std::string& key) {
            if (!store_.read(MemoryKind::Episodic, key).has_value()) return;
            ++report.replayed;
            ++counts[key];
            bus_.publish("hippocampus", "sleep.replay", {{"key", key}}, "sleep");
        };
        for (const auto& key : sequence) play(key);
        for (auto it = sequence.rbegin(); it != sequence.rend(); ++it) play(*it);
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
    EventBus& bus_;
    MemoryStore& store_;
    std::size_t min_repeats_;
    BrainState state_ = BrainState::Awake;
};

}  // namespace abrain
