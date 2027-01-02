#include <print>
#include <string>
#include <vector>

#include "core/event_bus.hpp"
#include "sensory/cochlea.hpp"

using namespace abrain;
using namespace abrain::sensory;

namespace {
std::vector<double> spec(double v = 0.0) { return std::vector<double>(8, v); }
double azimuth_of(const Event& ev) { return std::stod(ev.payload.at("azimuth")); }
}  // namespace

int main() {
    EventBus bus;
    Cochlea cochlea(bus);
    std::vector<Event> events;
    bus.subscribe("audio.", [&](const Event& ev) { events.push_back(ev); });
    auto l = spec();
    auto r = spec();
    if (cochlea.sample(l, r) != 0) { std::println(stderr, "FAIL: baseline must be silent"); return 1; }
    if (cochlea.sample(l, r) != 0) { std::println(stderr, "FAIL: static spectrum must be silent"); return 1; }
    l[2] = 0.1;
    if (cochlea.sample(l, r) != 0) { std::println(stderr, "FAIL: small change must be silent"); return 1; }
    l[2] = 0.9;
    if (cochlea.sample(l, r) != 1 || events.back().kind != "audio.onset" ||
        azimuth_of(events.back()) >= 0) {
        std::println(stderr, "FAIL: left onset with negative azimuth expected"); return 1;
    }
    l[2] = 0.0;
    if (cochlea.sample(l, r) != 1 || events.back().kind != "audio.offset") {
        std::println(stderr, "FAIL: offset expected"); return 1;
    }
    r[5] = 0.8;
    if (cochlea.sample(l, r) != 1 || azimuth_of(events.back()) <= 0) {
        std::println(stderr, "FAIL: right onset with positive azimuth expected"); return 1;
    }
    std::println("test_cochlea OK ({} events)", events.size());
    return 0;
}
