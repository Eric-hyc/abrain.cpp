#include <print>
#include <vector>

#include "core/cortex.hpp"
#include "core/event_bus.hpp"
#include "core/modulation.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    PredictiveCortex cortex(bus);
    std::vector<Event> errors;
    bus.subscribe("error.", [&](const Event& ev) { errors.push_back(ev); });
    if (cortex.observe("visual", 0.9) < 0.8 || errors.size() != 1) {
        std::println(stderr, "FAIL: surprise must emit prediction error"); return 1;
    }
    const double r2 = cortex.observe("visual", 0.9);
    if (r2 >= 0.9 || errors.size() != 2) {
        std::println(stderr, "FAIL: prediction must shrink residual"); return 1;
    }
    for (int i = 0; i < 10; ++i) cortex.observe("visual", 0.9);
    const std::size_t before = errors.size();
    cortex.observe("visual", 0.9);
    if (errors.size() != before) {
        std::println(stderr, "FAIL: predicted input must be silent"); return 1;
    }
    Neuromodulator nm;
    const double low = nm.effective_threshold(0.4);
    nm.on_novelty(0.9);
    nm.on_reward_prediction_error(1.0);
    if (nm.learning_rate(0.3) <= 0.3) {
        std::println(stderr, "FAIL: novelty must raise learning rate"); return 1;
    }
    if (!(low > 0.0 && low <= 0.4)) {
        std::println(stderr, "FAIL: threshold range"); return 1;
    }
    std::println("test_cortex OK");
    return 0;
}
