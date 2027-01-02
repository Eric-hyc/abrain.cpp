#include <print>
#include <vector>

#include "core/cerebellum.hpp"
#include "core/event_bus.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    ForwardModel model(bus);
    std::vector<Event> errors;
    bus.subscribe("forward.error", [&](const Event& ev) { errors.push_back(ev); });
    auto actual = [](double action, double state) { return 2.0 * action + 0.5 * state; };
    if (model.observe(1.0, 1.0, actual(1.0, 1.0)) < 2.0 || errors.size() != 1) {
        std::println(stderr, "FAIL: first prediction must err loudly"); return 1;
    }
    for (int i = 0; i < 40; ++i) model.observe(1.0, 1.0, actual(1.0, 1.0));
    if (std::abs(model.predict(1.0, 1.0) - actual(1.0, 1.0)) > 0.05) {
        std::println(stderr, "FAIL: forward model must converge"); return 1;
    }
    const std::size_t before = errors.size();
    model.observe(1.0, 1.0, actual(1.0, 1.0));
    if (errors.size() != before) {
        std::println(stderr, "FAIL: converged model must be quiet"); return 1;
    }
    std::println("test_cerebellum OK");
    return 0;
}
