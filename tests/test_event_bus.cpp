#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    // seq / tick monotonicity
    EventBus bus;
    auto e1 = bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    bus.clock().advance();
    auto e2 = bus.publish("cochlea", "audio.onset", {{"saliency", "0.5"}});
    if (!(e1.seq < e2.seq && e1.tick < e2.tick)) { std::cerr << "FAIL: seq/tick monotonic\n"; return 1; }

    // prefix subscription
    std::vector<std::string> seen;
    bus.subscribe("visual.", [&](const Event& ev) { seen.push_back(ev.kind); });
    bus.publish("retina", "visual.onset", {});
    bus.publish("cochlea", "audio.onset", {});
    if (!(seen.size() == 1 && seen[0] == "visual.onset")) { std::cerr << "FAIL: prefix subscription\n"; return 1; }

    // clock rejects backward step (explicit check: assert() is compiled out in Release)
    Clock clock;
    bool threw = false;
    try { clock.advance(-1); } catch (const std::invalid_argument&) { threw = true; }
    if (!threw) {
        std::cerr << "FAIL: clock.advance(-1) must throw\n";
        return 1;
    }

    std::cout << "test_event_bus OK\n";
    return 0;
}
