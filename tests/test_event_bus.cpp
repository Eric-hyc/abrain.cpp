#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    auto e1 = bus.publish("retina", "visual.onset", {{"saliency", "0.9"}});
    bus.clock().advance();
    auto e2 = bus.publish("cochlea", "audio.onset", {{"saliency", "0.5"}});
    assert(e1.seq < e2.seq && e1.tick < e2.tick);

    std::vector<std::string> seen;
    bus.subscribe("visual.", [&](const Event& ev) { seen.push_back(ev.kind); });
    bus.publish("retina", "visual.onset", {});
    bus.publish("cochlea", "audio.onset", {});
    assert(seen.size() == 1 && seen[0] == "visual.onset");

    Clock clock;
    bool threw = false;
    try { clock.advance(-1); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    std::cout << "test_event_bus OK\n";
    return 0;
}
