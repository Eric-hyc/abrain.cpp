#include <print>
#include <vector>

#include "core/basal_ganglia.hpp"
#include "core/event_bus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/probe.hpp"
#include "core/safety.hpp"
#include "core/thalamus_gate.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    Neuromodulator mod;
    MemoryStore store(bus);
    ThalamusGate gate(bus);
    BasalGanglia ganglia(bus);
    Probe probe(bus, mod, store, &gate);
    SafetySwitches safety(bus, gate, ganglia, mod, store);
    bus.publish("retina", "visual.onset", {{"saliency", "0.9"}}, "s1");
    auto snap = probe.snapshot();
    if (snap.gate_forwarded != 1 || snap.last_decision.find("visual.onset") == std::string::npos) {
        std::println(stderr, "FAIL: probe must trace gated decision"); return 1;
    }
    safety.emergency_stop();
    if (ganglia.select({{"draw", 1.0}}).has_value()) {
        std::println(stderr, "FAIL: emergency stop must abort"); return 1;
    }
    safety.freeze_attention(true);
    bus.publish("retina", "visual.onset", {{"saliency", "0.9"}}, "s2");
    if (probe.snapshot().gate_forwarded != 1) {
        std::println(stderr, "FAIL: frozen attention must drop visual"); return 1;
    }
    safety.freeze_attention(false);
    mod.on_reward_prediction_error(1.0);
    safety.reset_value();
    if (mod.state().dopamine != 0.0) {
        std::println(stderr, "FAIL: value reset must zero dopamine"); return 1;
    }
    store.write("k", MemoryKind::Semantic, {{"v", "1"}}, 1);
    safety.isolate_memory();
    if (store.read(MemoryKind::Semantic, "k").has_value()) {
        std::println(stderr, "FAIL: isolation must empty memory"); return 1;
    }
    safety.restore_memory();
    if (!store.read(MemoryKind::Semantic, "k").has_value()) {
        std::println(stderr, "FAIL: restore must bring memory back"); return 1;
    }
    std::println("test_probe_safety OK");
    return 0;
}
