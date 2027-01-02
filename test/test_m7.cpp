#include <print>
#include <vector>

#include "core/event_bus.hpp"
#include "core/modulation.hpp"
#include "../extension/other_model.hpp"
#include "../extension/roundtable.hpp"
#include "framework/env/adapters.hpp"

using namespace abrain;
using namespace abrain::sim;

int main() {
    EventBus bus;
    Roundtable table(bus);
    table.join("agent-a");
    table.join("agent-b");
    table.join("agent-c");
    auto turns = table.run_round({"look", "speak", "draw"});
    if (turns.size() != 3 || turns[0].agent_id != "agent-a" ||
        turns[1].action != "speak" || turns[2].action != "draw") {
        std::println(stderr, "FAIL: roundtable must rotate through all agents"); return 1;
    }
    OtherModel other_b("agent-b");
    other_b.observe("draw");
    other_b.observe("speak");
    other_b.observe("draw");
    if (!other_b.predict_next().has_value() || *other_b.predict_next() != "draw") {
        std::println(stderr, "FAIL: other-model must predict the frequent action"); return 1;
    }
    Neuromodulator mod;
    Roundtable::apply_social_feedback(mod, 0.8);
    if (mod.state().dopamine != 0.8) {
        std::println(stderr, "FAIL: social feedback must modulate dopamine"); return 1;
    }
    StudioAdapter studio;
    DesktopAdapter desktop;
    const std::string self_state = "goal:draw_cat hand:(3,2)";
    if (studio.describe_self(self_state) != "studio:goal:draw_cat hand:(3,2)" ||
        desktop.describe_self(self_state) != "desktop:goal:draw_cat hand:(3,2)" ||
        studio.info().canvas_width != 8 || desktop.info().canvas_width != 16) {
        std::println(stderr, "FAIL: adapters must carry self-state across rooms"); return 1;
    }
    std::println("test_m7 OK");
    return 0;
}
