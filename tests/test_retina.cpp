#include <iostream>
#include <vector>

#include "core/event_bus.hpp"
#include "sensory/retina.hpp"

using namespace abrain;
using namespace abrain::sensory;

namespace {
std::vector<double> frame8(double v = 0.0) { return std::vector<double>(64, v); }
}  // namespace

int main() {
    EventBus bus;
    Retina retina(bus);
    std::vector<Event> events;
    bus.subscribe("visual.", [&](const Event& ev) { events.push_back(ev); });

    // Baseline: first sample establishes prev; identical frame emits nothing.
    auto f = frame8();
    if (retina.sample(f) != 0) { std::cerr << "FAIL: baseline must be silent\n"; return 1; }
    if (retina.sample(f) != 0) { std::cerr << "FAIL: static frame must be silent\n"; return 1; }

    // Fovea (center 4,4): small change fires.
    f[4 * 8 + 4] = 0.2;
    if (retina.sample(f) != 1 || events.back().kind != "visual.onset") {
        std::cerr << "FAIL: fovea onset expected\n"; return 1;
    }
    // Periphery (0,0): same magnitude is below periphery threshold.
    f[0] = 0.2;
    if (retina.sample(f) != 0) { std::cerr << "FAIL: periphery 0.2 must be silent\n"; return 1; }
    f[0] = 0.6;  // delta +0.4 from 0.2, above periphery threshold
    if (retina.sample(f) != 1) { std::cerr << "FAIL: periphery delta 0.4 must fire\n"; return 1; }

    // Negative delta -> offset.
    f[4 * 8 + 4] = 0.0;
    if (retina.sample(f) != 1 || events.back().kind != "visual.offset") {
        std::cerr << "FAIL: fovea offset expected\n"; return 1;
    }

    // Gaze shift: (0,0) becomes fovea, so a small change now fires.
    retina.gaze_at(0, 0);
    f[0] = 0.8;  // delta +0.2 from 0.6
    if (retina.sample(f) != 1) { std::cerr << "FAIL: gaze-shifted fovea must fire\n"; return 1; }

    std::cout << "test_retina OK (" << events.size() << " events)\n";
    return 0;
}
