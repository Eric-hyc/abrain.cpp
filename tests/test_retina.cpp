#include <print>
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
    auto f = frame8();
    if (retina.sample(f) != 0) { std::println(stderr, "FAIL: baseline must be silent"); return 1; }
    if (retina.sample(f) != 0) { std::println(stderr, "FAIL: static frame must be silent"); return 1; }
    f[4 * 8 + 4] = 0.2;
    if (retina.sample(f) != 1 || events.back().kind != "visual.onset") {
        std::println(stderr, "FAIL: fovea onset expected"); return 1;
    }
    f[0] = 0.2;
    if (retina.sample(f) != 0) { std::println(stderr, "FAIL: periphery 0.2 must be silent"); return 1; }
    f[0] = 0.6;
    if (retina.sample(f) != 1) { std::println(stderr, "FAIL: periphery delta 0.4 must fire"); return 1; }
    f[4 * 8 + 4] = 0.0;
    if (retina.sample(f) != 1 || events.back().kind != "visual.offset") {
        std::println(stderr, "FAIL: fovea offset expected"); return 1;
    }
    retina.gaze_at(0, 0);
    f[0] = 0.8;
    if (retina.sample(f) != 1) { std::println(stderr, "FAIL: gaze-shifted fovea must fire
"); return 1; }
    std::println("test_retina OK ({} events)", events.size());
    return 0;
}
