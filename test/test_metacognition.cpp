#include <cmath>
#include <print>

#include "core/event_bus.hpp"
#include "core/metacognition.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    Metacognition meta(bus);
    if (meta.score(0.9, true) != MetaAdvice::Proceed) {
        std::println(stderr, "FAIL: confident+correct must proceed"); return 1;
    }
    if (meta.score(0.9, false) != MetaAdvice::Rollback) {
        std::println(stderr, "FAIL: confident mistake must suggest rollback"); return 1;
    }
    if (meta.score(0.4, false) != MetaAdvice::Uncertain) {
        std::println(stderr, "FAIL: low-confidence error must be uncertain"); return 1;
    }
    if (meta.score(0.4, true) != MetaAdvice::Replay) {
        std::println(stderr, "FAIL: unsure correctness must suggest replay"); return 1;
    }
    if (meta.count() != 4 || meta.accuracy() != 0.5) {
        std::println(stderr, "FAIL: accuracy must be 0.5"); return 1;
    }
    if (std::abs(meta.calibration_error() - 0.5) > 1e-9) {
        std::println(stderr, "FAIL: calibration error must be 0.5, got {}", meta.calibration_error());
        return 1;
    }
    std::println("test_metacognition OK");
    return 0;
}
