#pragma once
// Memory store (M2). C++23, standard library only.
// Three kinds, kept isolated: episodic / semantic / procedural.
// Every write appends a memory.write audit event on the bus.
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain {

enum class MemoryKind { Episodic, Semantic, Procedural };

struct MemoryEntry {
    std::string key;
    MemoryKind kind = MemoryKind::Episodic;
    std::map<std::string, std::string> value;
    std::int64_t tick = 0;
};

class MemoryStore {
   public:
    explicit MemoryStore(EventBus& bus) : bus_(bus) {}
    void write(const std::string& key, MemoryKind kind,
               std::map<std::string, std::string> value, std::int64_t tick) {
        entries_[kind][key] = MemoryEntry{key, kind, std::move(value), tick};
        bus_.publish("memory", "memory.write",
                     {{"key", key}, {"kind", kind_name(kind)}}, "memory");
    }
    [[nodiscard]] std::optional<MemoryEntry> read(MemoryKind kind, const std::string& key) const {
        auto kit = entries_.find(kind);
        if (kit == entries_.end()) return std::nullopt;
        auto it = kit->second.find(key);
        if (it == kit->second.end()) return std::nullopt;
        return it->second;
    }
    [[nodiscard]] std::vector<MemoryEntry> query(
        MemoryKind kind, const std::map<std::string, std::string>& predicate,
        std::size_t limit = 10) const {
        std::vector<MemoryEntry> out;
        auto kit = entries_.find(kind);
        if (kit == entries_.end()) return out;
        for (const auto& [key, entry] : kit->second) {
            bool match = true;
            for (const auto& [field, want] : predicate) {
                auto it = entry.value.find(field);
                if (it == entry.value.end() || it->second != want) { match = false; break; }
            }
            if (match) { out.push_back(entry); if (out.size() >= limit) break; }
        }
        return out;
    }
    void clear() { entries_.clear(); }
    [[nodiscard]] std::size_t size(MemoryKind kind) const {
        auto kit = entries_.find(kind);
        return kit == entries_.end() ? 0 : kit->second.size();
    }
    static const char* kind_name(MemoryKind kind) {
        switch (kind) {
            case MemoryKind::Episodic: return "episodic";
            case MemoryKind::Semantic: return "semantic";
            case MemoryKind::Procedural: return "procedural";
        }
        return "episodic";
    }
   private:
    EventBus& bus_;
    std::map<MemoryKind, std::map<std::string, MemoryEntry>> entries_;
};

}  // namespace abrain
