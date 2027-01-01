#pragma once
// Working memory (M1). C++23, standard library only.
// Capacity-limited, FIFO eviction. Subscribes to gated.forward and stores
// each forwarded event under its origin_kind; explicit store() is also
// available for tests / non-gated content.
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

struct WorkingEntry {
    std::string key;
    std::map<std::string, std::string> payload;
    std::int64_t tick = 0;
};

class WorkingMemory {
   public:
    explicit WorkingMemory(EventBus& bus, std::size_t capacity = 4)
        : capacity_(capacity == 0 ? 1 : capacity) {
        bus.subscribe("gated.forward", [this](const Event& ev) {
            auto it = ev.payload.find("origin_kind");
            store(it == ev.payload.end() ? ev.kind : it->second, ev.payload, ev.tick);
        });
    }
    void store(const std::string& key, std::map<std::string, std::string> payload,
               std::int64_t tick) {
        for (auto& e : entries_) {
            if (e.key == key) { e.payload = std::move(payload); e.tick = tick; return; }
        }
        if (entries_.size() >= capacity_) entries_.pop_front();
        entries_.push_back({key, std::move(payload), tick});
    }
    [[nodiscard]] std::optional<WorkingEntry> recall(const std::string& key) const {
        for (const auto& e : entries_) if (e.key == key) return e;
        return std::nullopt;
    }
    [[nodiscard]] std::size_t size() const { return entries_.size(); }
    [[nodiscard]] std::size_t capacity() const { return capacity_; }
    void clear() { entries_.clear(); }
   private:
    std::size_t capacity_;
    std::deque<WorkingEntry> entries_;
};

}  // namespace abrain
