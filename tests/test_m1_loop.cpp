#include <print>
#include <vector>

#include "core/action_selection.hpp"
#include "core/event_bus.hpp"
#include "core/thalamus_gate.hpp"
#include "core/working_memory.hpp"
#include "sensory/cochlea.hpp"
#include "sensory/retina.hpp"

using namespace abrain;
using namespace abrain::sensory;

int main() {
    EventBus bus;
    ThalamusGate gate(bus);
    WorkingMemory wm(bus, 4);
    ActionSelection selector(bus);
    Retina retina(bus);
    Cochlea cochlea(bus);
    std::vector<Event> commands;
    std::vector<Event> feedback;
    bus.subscribe("action.command", [&](const Event& ev) { commands.push_back(ev); });
    bus.subscribe("action.done", [&](const Event& ev) { feedback.push_back(ev); });
    std::vector<double> frame(64, 0.0);
    std::vector<double> l(8, 0.0), r(8, 0.0);
    retina.sample(frame, "stim-1");
    cochlea.sample(l, r, "stim-1");
    if (selector.act()) { std::println(stderr, "FAIL: no stimulus, no action"); return 1; }
    frame[4 * 8 + 4] = 0.9;
    bus.clock().advance();
    if (retina.sample(frame, "stim-2") != 1) {
        std::println(stderr, "FAIL: retina must emit one event"); return 1;
    }
    if (!selector.act() || commands.size() != 1 ||
        commands.back().payload.at("action") != "gaze_to" || commands.back().causal_id != "stim-2") {
        std::println(stderr, "FAIL: expected gaze_to for stim-2"); return 1;
    }
    if (!wm.recall("visual.onset").has_value()) {
        std::println(stderr, "FAIL: working memory must hold visual.onset"); return 1;
    }
    bus.publish("env", "action.done", {{"action", "gaze_to"}}, "stim-2");
    if (feedback.size() != 1 || feedback[0].causal_id != "stim-2") {
        std::println(stderr, "FAIL: env feedback must echo causal_id"); return 1;
    }
    bus.clock().advance();
    r[3] = 0.9;
    if (cochlea.sample(l, r, "stim-3") != 1) {
        std::println(stderr, "FAIL: cochlea must emit one event"); return 1;
    }
    if (!selector.act() || commands.back().payload.at("action") != "listen_to") {
        std::println(stderr, "FAIL: expected listen_to for stim-3"); return 1;
    }
    std::println("test_m1_loop OK");
    return 0;
}
