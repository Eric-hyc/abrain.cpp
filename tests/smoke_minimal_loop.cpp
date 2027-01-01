// Minimal-loop smoke: sense -> gate -> action -> feedback (M0 stub over EventBus).
#include <print>
#include <vector>

#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    std::vector<Event> feedback;
    bus.subscribe("action.done", [&](const Event& ev) { feedback.push_back(ev); });
    bus.publish("retina", "visual.onset", {{"saliency", "0.8"}}, "stim-1");
    bus.clock().advance();
    bus.publish("thalamus", "action.command", {{"action", "gaze_to"}}, "stim-1");
    bus.clock().advance();
    bus.publish("env", "action.done", {{"action", "gaze_to"}}, "stim-1");
    if (feedback.size() != 1 || feedback[0].causal_id != "stim-1") {
        std::println(stderr, "FAIL: expected one action.done with causal_id stim-1");
        return 1;
    }
    std::println("smoke OK: {} events", bus.history().size());
    return 0;
}
