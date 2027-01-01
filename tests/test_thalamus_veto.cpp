#include <print>
#include <vector>

#include "core/event_bus.hpp"
#include "core/thalamus_gate.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    ThalamusGate gate(bus, {.saliency_threshold = 0.3, .max_per_tick = 4, .veto_ticks = 1});
    std::vector<Event> forwarded;
    std::vector<Event> vetoed;
    bus.subscribe("gated.forward", [&](const Event& ev) { forwarded.push_back(ev); });
    bus.subscribe("gated.veto", [&](const Event& ev) { vetoed.push_back(ev); });
    bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.9"}});
    if (forwarded.size() != 1 || vetoed.size() != 1 || gate.vetoed() != 1) {
        std::println(stderr, "FAIL: cross-channel veto expected"); return 1;
    }
    bus.clock().advance(2);
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.9"}});
    if (forwarded.size() != 2) { std::println(stderr, "FAIL: veto must expire"); return 1; }
    gate.set_bias("visual.", 0.2);
    bus.clock().advance();
    bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    if (forwarded.size() != 2) { std::println(stderr, "FAIL: bias must suppress visual"); return 1; }
    gate.set_bias("audio.", 2.0);
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.2"}});
    if (forwarded.size() != 3) { std::println(stderr, "FAIL: bias must boost audio"); return 1; }
    std::println("test_thalamus_veto OK");
    return 0;
}
