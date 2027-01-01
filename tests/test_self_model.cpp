#include <print>

#include "core/event_bus.hpp"
#include "core/modulation.hpp"
#include "core/self_model.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    Neuromodulator mod;
    SelfModel self(bus, mod);
    self.set_goal("draw_cat");
    self.set_attention("visual");
    self.set_hand(3, 2);
    self.issue_action("draw_stroke", 1.0, "c1");
    if (!self.observe_feedback(1.05) || !self.last_was_self()) {
        std::println(stderr, "FAIL: matching feedback must be self-caused"); return 1;
    }
    self.issue_action("draw_stroke", 1.0, "c2");
    if (self.observe_feedback(0.1) || self.last_was_self()) {
        std::println(stderr, "FAIL: mismatched feedback must be external"); return 1;
    }
    if (self.observe_feedback(1.0)) {
        std::println(stderr, "FAIL: no pending action must be external"); return 1;
    }
    if (self.report_what_did() != "I did: draw_stroke") {
        std::println(stderr, "FAIL: self must report what it did"); return 1;
    }
    auto state = self.state();
    if (state.current_goal != "draw_cat" || state.hand_x != 3 || state.hand_y != 2) {
        std::println(stderr, "FAIL: self state vector"); return 1;
    }
    std::println("test_self_model OK");
    return 0;
}
