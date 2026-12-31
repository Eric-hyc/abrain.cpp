// Minimal-loop smoke: sense -> gate -> action -> feedback (M0 stub over EventBus).
#include <cassert>
#include <iostream>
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
    assert(feedback.size() == 1);
    assert(feedback[0].causal_id == "stim-1");
    std::cout << "smoke OK: " << bus.history().size() << " events\n";
    return 0;
}
