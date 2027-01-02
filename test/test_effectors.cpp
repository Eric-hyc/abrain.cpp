#include <print>
#include <vector>

#include "core/action_planner.hpp"
#include "core/basal_ganglia.hpp"
#include "core/event_bus.hpp"
#include "effectors/drawing.hpp"
#include "effectors/speech.hpp"

using namespace abrain;
using namespace abrain::effectors;

int main() {
    EventBus bus;
    BasalGanglia ganglia(bus);
    Drawing drawing(bus);
    Speech speech(bus);
    ActionPlanner planner(bus, ganglia, drawing, speech);
    if (!planner.plan_draw_cat(3, 2)) {
        std::println(stderr, "FAIL: plan_draw_cat must succeed"); return 1;
    }
    if (drawing.canvas().size() != 2 || drawing.canvas().back().x != 3 ||
        drawing.canvas().back().y != 2) {
        std::println(stderr, "FAIL: self-corrected stroke must land on target"); return 1;
    }
    std::vector<Event> phonemes;
    bus.subscribe("phoneme", [&](const Event& ev) { phonemes.push_back(ev); });
    if (!planner.plan_say_hello()) {
        std::println(stderr, "FAIL: plan_say_hello must succeed"); return 1;
    }
    if (phonemes.size() != 4 || phonemes[0].payload.at("phoneme") != "h") {
        std::println(stderr, "FAIL: hello phoneme sequence"); return 1;
    }
    std::println("test_effectors OK");
    return 0;
}
