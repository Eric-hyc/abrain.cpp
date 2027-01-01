#pragma once
// Explainability probe (M5.1). C++23, standard library only.
// Any decision can be traced: sense -> gate -> memory -> modulation ->
// action. The probe only observes; it never changes behaviour.
#include <map>
#include <string>
#include <vector>

#include "core/event_bus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/thalamus_gate.hpp"

namespace abrain {

struct ProbeSnapshot {
    NeuromodState modulation;
    std::uint64_t gate_forwarded = 0;
    std::uint64_t gate_dropped = 0;
    std::uint64_t gate_vetoed = 0;
    std::size_t episodic = 0;
    std::size_t semantic = 0;
    std::size_t procedural = 0;
    std::string last_decision;
    double confidence = 0.0;
};

class Probe {
   public:
    Probe(EventBus& bus, const Neuromodulator& mod, const MemoryStore& store,
          const ThalamusGate* gate = nullptr)
        : bus_(bus), mod_(mod), store_(store), gate_(gate) {
        bus_.subscribe("gated.forward", [this](const Event& ev) { note(ev); });
        bus_.subscribe("gated.drop", [this](const Event& ev) { note(ev); });
        bus_.subscribe("gated.veto", [this](const Event& ev) { note(ev); });
        bus_.subscribe("action.command", [this](const Event& ev) {
            last_decision_ = "action.command " + payload_or(ev, "action", "?");
        });
    }
    [[nodiscard]] ProbeSnapshot snapshot() const {
        ProbeSnapshot snap;
        snap.modulation = mod_.state();
        if (gate_) {
            snap.gate_forwarded = gate_->forwarded();
            snap.gate_dropped = gate_->dropped();
            snap.gate_vetoed = gate_->vetoed();
        }
        snap.episodic = store_.size(MemoryKind::Episodic);
        snap.semantic = store_.size(MemoryKind::Semantic);
        snap.procedural = store_.size(MemoryKind::Procedural);
        snap.last_decision = last_decision_;
        snap.confidence = last_confidence_;
        return snap;
    }
    [[nodiscard]] std::vector<std::string> trace() const { return trace_; }
   private:
    static std::string payload_or(const Event& ev, const std::string& key,
                                  const std::string& fallback) {
        auto it = ev.payload.find(key);
        return it == ev.payload.end() ? fallback : it->second;
    }
    void note(const Event& ev) {
        last_decision_ = ev.kind + " " + payload_or(ev, "origin_kind", "?");
        auto it = ev.payload.find("saliency");
        if (it != ev.payload.end()) {
            try { last_confidence_ = std::stod(it->second); } catch (...) {}
        }
        trace_.push_back(last_decision_);
        if (trace_.size() > 64) trace_.erase(trace_.begin());
    }
    EventBus& bus_;
    const Neuromodulator& mod_;
    const MemoryStore& store_;
    const ThalamusGate* gate_;
    std::string last_decision_;
    double last_confidence_ = 0.0;
    std::vector<std::string> trace_;
};

}  // namespace abrain
