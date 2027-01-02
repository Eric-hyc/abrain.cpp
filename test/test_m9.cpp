#include <print>

#include "sim/config.hpp"
#include "sim/detailed_neuron.hpp"
#include "sim/support_systems.hpp"
#include "sim/training_package.hpp"

using namespace abrain::sim;

int main() {
    DetailedNeuron n("detailed", 2);
    bool fired = false;
    for (std::int64_t t = 0; t < 30; ++t) fired = n.step(1.0, t) || fired;
    if (!fired) { std::println(stderr, "FAIL: detailed neuron must fire on strong input"); return 1; }
    if (n.compartment_count() != 2) { std::println(stderr, "FAIL: morphology compartments"); return 1; }
    Glia glia;
    glia.absorb(1.0);
    if (glia.threshold_shift() <= 0.0) {
        std::println(stderr, "FAIL: glia must shift threshold"); return 1;
    }
    Neurovascular nv;
    const double before = nv.firing_gain();
    nv.demand(1.0);
    if (nv.firing_gain() <= before) {
        std::println(stderr, "FAIL: demand must raise supply/gain"); return 1;
    }
    TrainingConfig cfg;
    if (!cfg.validate() || !tiny_tier().runnable_here || theoretical_tier().runnable_here) {
        std::println(stderr, "FAIL: tier validation"); return 1;
    }
    TrainingHarness harness(cfg);
    auto report = harness.run_smoke([](std::size_t) {
        return DataBatch{{1.0, 0.5}, {1.0, 0.5}};
    });
    if (!report.converged || report.steps == 0) {
        std::println(stderr, "FAIL: harness smoke must converge"); return 1;
    }
    std::println("test_m9 OK");
    return 0;
}
