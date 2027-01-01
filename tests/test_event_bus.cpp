#include <print>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    auto e1 = bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    bus.clock().advance();
    auto e2 = bus.publish("cochlea", "audio.onset", {{"saliency", "0.5"}});
    if (!(e1.seq < e2.seq && e1.tick < e2.tick)) { std::println(stderr, "FAIL: seq/tick monotonic"); return 1; }
    std::vector<std::string> seen;
    bus.subscribe("visual.", [&](const Event& ev) { seen.push_back(ev.kind); });
    bus.publish("retina", "visual.onset", {});
    bus.publish("cochlea", "audio.onset", {});
    if (!(seen.size() == 1 && seen[0] == "visual.onset")) { std::println(stderr, "FAIL: prefix subscription"); return 1; }
    Clock clock;
    bool threw = false;
    try { clock.advance(-1); } catch (const std::invalid_argument&) { threw = true; }
    if (!threw) {
        std::println(stderr, "FAIL: clock.advance(-1) must throw");
        return 1;
    }
    std::println("test_event_bus OK");
    return 0;
}
