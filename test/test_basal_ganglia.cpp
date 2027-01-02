#include <print>
#include <vector>

#include "core/basal_ganglia.hpp"
#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    BasalGanglia ganglia(bus);
    std::vector<Event> released;
    std::vector<Event> suppressed;
    bus.subscribe("action.released", [&](const Event& ev) { released.push_back(ev); });
    bus.subscribe("action.suppressed", [&](const Event& ev) { suppressed.push_back(ev); });
    auto winner = ganglia.select({{"gaze_to", 0.4}, {"draw_stroke", 0.9}, {"speak", 0.6}});
    if (!winner || *winner != "draw_stroke" || released.size() != 1 || suppressed.size() != 2) {
        std::println(stderr, "FAIL: direct release + indirect suppression"); return 1;
    }
    ganglia.brake();
    if (ganglia.select({{"gaze_to", 0.9}}).has_value()) {
        std::println(stderr, "FAIL: brake must abort"); return 1;
    }
    if (!ganglia.select({{"gaze_to", 0.9}}).has_value()) {
        std::println(stderr, "FAIL: brake must be one-shot"); return 1;
    }
    std::println("test_basal_ganglia OK");
    return 0;
}
