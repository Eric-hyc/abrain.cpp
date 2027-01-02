#include <print>
#include <vector>

#include "core/action_planner.hpp"
#include "core/autobiography.hpp"
#include "core/basal_ganglia.hpp"
#include "core/dialogue.hpp"
#include "core/event_bus.hpp"
#include "core/modulation.hpp"
#include "core/probe.hpp"
#include "core/self_model.hpp"
#include "core/thalamus_gate.hpp"
#include "effectors/drawing.hpp"
#include "effectors/speech.hpp"
#include "sensory/cochlea.hpp"
#include "sensory/retina.hpp"

using namespace abrain;
using namespace abrain::effectors;
using namespace abrain::sensory;

int main() {
    EventBus bus;
    Neuromodulator mod;
    MemoryStore store(bus);
    ThalamusGate gate(bus);
    BasalGanglia ganglia(bus);
    Drawing drawing(bus);
    Speech speech(bus);
    ActionPlanner planner(bus, ganglia, drawing, speech);
    Dialogue dialogue(planner);
    Retina retina(bus);
    Cochlea cochlea(bus);
    SelfModel self(bus, mod);
    Probe probe(bus, mod, store, &gate);
    Autobiography diary;
    std::vector<double> frame(64, 0.0);
    retina.sample(frame, "eval-1");
    frame[4 * 8 + 4] = 0.9;
    if (retina.sample(frame, "eval-1") != 1) {
        std::println(stderr, "FAIL: vision"); return 1;
    }
    self.issue_action("gaze_to", 1.0, "eval-1");
    if (!self.observe_feedback(1.0)) {
        std::println(stderr, "FAIL: self-attribution"); return 1;
    }
    std::vector<double> l(8, 0.0), r(8, 0.0);
    cochlea.sample(l, r, "eval-2");
    r[3] = 0.9;
    if (cochlea.sample(l, r, "eval-2") != 1) {
        std::println(stderr, "FAIL: hearing"); return 1;
    }
    if (!dialogue.handle("draw cat at 3 2") ||
        drawing.canvas().back().x != 3 || drawing.canvas().back().y != 2) {
        std::println(stderr, "FAIL: draw instruction"); return 1;
    }
    if (!dialogue.handle("say hello")) {
        std::println(stderr, "FAIL: say instruction"); return 1;
    }
    diary.record({"self", "draw cat", "studio", "success", 1, mod.state()});
    if (diary.narrate_self().size() != 1) {
        std::println(stderr, "FAIL: autobiography"); return 1;
    }
    if (probe.snapshot().gate_forwarded == 0) {
        std::println(stderr, "FAIL: probe must see gated decisions"); return 1;
    }
    std::println("test_comprehensive OK");
    return 0;
}
