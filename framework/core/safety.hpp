#pragma once
// Safety switches (M5.1). C++23, standard library only.
// Emergency stop, attention freeze, value reset, memory isolation.
// Switches only gate behaviour; they never delete evidence.
#include <optional>
#include <string>

#include "core/basal_ganglia.hpp"
#include "core/fork.hpp"
#include "core/event_bus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/thalamus_gate.hpp"

namespace abrain {

class SafetySwitches {
   public:
    SafetySwitches(EventBus& bus, ThalamusGate& gate, BasalGanglia& ganglia,
                   Neuromodulator& mod, MemoryStore& store)
        : bus_(bus), gate_(gate), ganglia_(ganglia), mod_(mod), store_(store) {}
    void emergency_stop() {
        ganglia_.brake();
        bus_.publish("safety", "safety.emergency_stop", {}, "safety");
    }
    void freeze_attention(bool on) {
        gate_.set_bias("visual.", on ? 0.0 : 1.0);
        bus_.publish("safety", on ? "safety.attention_freeze" : "safety.attention_resume",
                     {}, "safety");
    }
    void reset_value() {
        mod_.on_reward_prediction_error(0.0);
        mod_.set_arousal(0.5);
        bus_.publish("safety", "safety.value_reset", {}, "safety");
    }
    void isolate_memory() {
        snapshot_ = capture_snapshot(store_, mod_);
        store_.clear();
        bus_.publish("safety", "safety.memory_isolated", {}, "safety");
    }
    void restore_memory() {
        if (snapshot_) {
            restore_snapshot(store_, *snapshot_);
            bus_.publish("safety", "safety.memory_restored", {}, "safety");
        }
    }
   private:
    EventBus& bus_;
    ThalamusGate& gate_;
    BasalGanglia& ganglia_;
    Neuromodulator& mod_;
    MemoryStore& store_;
    std::optional<BrainSnapshot> snapshot_;
};

}  // namespace abrain
