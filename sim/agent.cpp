// abrain agent runtime (M0-M5 integration). No neural network, no LLM.
// A scripted world drives the brain: frames/sounds arrive, the agent
// perceives, gates, remembers, selects, acts, checks its own feedback
// (self vs external), recovers when disturbed, then sleeps and
// consolidates. Exit code 0 = all scripted tasks completed.
#include <print>
#include <vector>

#include "core/action_planner.hpp"
#include "core/basal_ganglia.hpp"
#include "core/binding.hpp"
#include "core/dialogue.hpp"
#include "core/event_bus.hpp"
#include "core/hippocampus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/self_model.hpp"
#include "core/thalamus_gate.hpp"
#include "core/working_memory.hpp"
#include "effectors/drawing.hpp"
#include "effectors/speech.hpp"
#include "sensory/cochlea.hpp"
#include "sensory/retina.hpp"

using namespace abrain;
using namespace abrain::effectors;
using namespace abrain::sensory;

namespace {
int fail(const char* msg) {
    std::println(stderr, "AGENT FAIL: {}", msg);
    return 1;
}
}  // namespace

int main() {
    EventBus bus;
    Neuromodulator mod;
    MemoryStore store(bus);
    ThalamusGate gate(bus);
    WorkingMemory wm(bus, 8);
    BasalGanglia ganglia(bus);
    Drawing drawing(bus);
    Speech speech(bus);
    ActionPlanner planner(bus, ganglia, drawing, speech);
    Dialogue dialogue(planner);
    Retina retina(bus);
    Cochlea cochlea(bus);
    Binding binding(bus, store, 2);
    Hippocampus hippo(bus, store, 2);
    SelfModel self(bus, mod);
    std::vector<double> frame(64, 0.0);
    retina.sample(frame, "t1");
    frame[4 * 8 + 4] = 0.9;
    if (retina.sample(frame, "t1") != 1) return fail("retina must see the spot");
    self.issue_action("gaze_to", 1.0, "t1");
    if (!self.observe_feedback(1.0)) return fail("own gaze must be self-caused");
    std::vector<double> l(8, 0.0), r(8, 0.0);
    cochlea.sample(l, r, "t2");
    r[3] = 0.9;
    if (cochlea.sample(l, r, "t2") != 1) return fail("cochlea must hear the transient");
    if (!dialogue.handle("draw cat at 3 2")) return fail("draw instruction failed");
    if (drawing.canvas().back().x != 3 || drawing.canvas().back().y != 2) {
        return fail("drawing must land on target after correction");
    }
    self.issue_action("draw_stroke", 1.0, "t3");
    if (self.observe_feedback(0.1) || !self.needs_recheck()) {
        return fail("external disturbance must trigger recheck");
    }
    self.recheck();
    self.issue_action("gaze_to", 1.0, "t4");
    if (!self.observe_feedback(1.0)) return fail("recheck must restore self-causation");
    store.write("ep:cat", MemoryKind::Episodic, {{"goal", "draw_cat"}}, 1);
    hippo.sleep();
    auto report = hippo.sleep_replay({"ep:cat", "ep:cat"});
    hippo.wake();
    if (report.consolidated != 1 || !store.read(MemoryKind::Semantic, "ep:cat").has_value()) {
        return fail("sleep must consolidate repeated episodes");
    }
    std::println("AGENT OK: look, listen, draw, recover, sleep-consolidate");
    return 0;
}
