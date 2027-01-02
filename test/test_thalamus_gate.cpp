#include <print>
#include <vector>

#include "core/event_bus.hpp"
#include "core/thalamus_gate.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    ThalamusGate gate(bus);
    std::vector<Event> forwarded;
    std::vector<Event> dropped;
    bus.subscribe("gated.forward", [&](const Event& ev) { forwarded.push_back(ev); });
    bus.subscribe("gated.drop", [&](const Event& ev) { dropped.push_back(ev); });
    bus.publish("retina", "visual.onset", {{"saliency", "0.1"}});
    if (forwarded.size() != 0 || dropped.size() != 1) {
        std::println(stderr, "FAIL: low saliency must drop"); return 1;
    }
    bus.publish("retina", "visual.onset", {{"saliency", "0.8"}});
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.9"}});
    if (forwarded.size() != 2) { std::println(stderr, "FAIL: two high must forward"); return 1; }
    bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    if (forwarded.size() != 2 || dropped.size() != 2) {
        std::println(stderr, "FAIL: quota must drop third event"); return 1;
    }
    bus.clock().advance();
    bus.publish("retina", "visual.onset", {{"saliency", "0.8"}});
    if (forwarded.size() != 3) { std::println(stderr, "FAIL: next tick must forward again"); return 1; }
    if (gate.forwarded() != 3 || gate.dropped() != 2) {
        std::println(stderr, "FAIL: counters mismatch"); return 1;
    }
    std::println("test_thalamus_gate OK");
    return 0;
}
