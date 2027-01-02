#include <print>
#include <vector>

#include "core/action_planner.hpp"
#include "core/basal_ganglia.hpp"
#include "core/dialogue.hpp"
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
    Dialogue dialogue(planner);
    if (dialogue.handle("again").has_value()) {
        std::println(stderr, "FAIL: again without history must do nothing"); return 1;
    }
    auto goal = dialogue.handle("draw cat at 3 2");
    if (!goal || goal->kind != "draw_cat" || drawing.canvas().size() != 2 ||
        drawing.canvas().back().x != 3 || drawing.canvas().back().y != 2) {
        std::println(stderr, "FAIL: draw instruction must draw and correct"); return 1;
    }
    if (!dialogue.handle("again").has_value() ||
        drawing.canvas().back().x != 3 || drawing.canvas().back().y != 2) {
        std::println(stderr, "FAIL: again must repeat last goal and land on target"); return 1;
    }
    const std::size_t after_again = drawing.canvas().size();
    std::vector<Event> phonemes;
    bus.subscribe("phoneme", [&](const Event& ev) { phonemes.push_back(ev); });
    if (!dialogue.handle("say hello").has_value() || phonemes.size() != 4) {
        std::println(stderr, "FAIL: say hello must utter phonemes"); return 1;
    }
    if (!dialogue.handle("again").has_value() || phonemes.size() != 8 ||
        drawing.canvas().size() != after_again) {
        std::println(stderr, "FAIL: again must repeat the latest goal"); return 1;
    }
    if (dialogue.handle("fly to the moon").has_value()) {
        std::println(stderr, "FAIL: unknown command must do nothing"); return 1;
    }
    std::println("test_m3_loop OK");
    return 0;
}
