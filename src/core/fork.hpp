#pragma once
// Digital advantage: state forking (brain refactor). C++23, stdlib only.
// Brains cannot copy themselves; computers can. Snapshot memory stores +
// neuromodulation, practise in a fork, then roll back or commit.
#include <vector>

#include "core/memory_store.hpp"
#include "core/modulation.hpp"

namespace abrain {

struct BrainSnapshot {
    std::vector<MemoryEntry> episodic;
    std::vector<MemoryEntry> semantic;
    std::vector<MemoryEntry> procedural;
    NeuromodState modulation;
};

inline BrainSnapshot capture_snapshot(const MemoryStore& store, const Neuromodulator& mod) {
    BrainSnapshot snap;
    snap.modulation = mod.state();
    for (auto kind : {MemoryKind::Episodic, MemoryKind::Semantic, MemoryKind::Procedural}) {
        auto all = store.query(kind, {}, 100000);
        auto& dst = kind == MemoryKind::Episodic ? snap.episodic
                    : kind == MemoryKind::Semantic ? snap.semantic : snap.procedural;
        dst = std::move(all);
    }
    return snap;
}

inline void restore_snapshot(MemoryStore& store, const BrainSnapshot& snap) {
    store.clear();
    for (const auto& e : snap.episodic) store.write(e.key, MemoryKind::Episodic, e.value, e.tick);
    for (const auto& e : snap.semantic) store.write(e.key, MemoryKind::Semantic, e.value, e.tick);
    for (const auto& e : snap.procedural)
        store.write(e.key, MemoryKind::Procedural, e.value, e.tick);
}

}  // namespace abrain
