#include <print>

#include "neurons/backbone.hpp"

using namespace abrain::neurons;

int main() {
    SpikingLayer layer(8);
    std::size_t spikes = 0;
    for (std::int64_t t = 0; t < 1000; ++t) {
        if (t % 20 == 0 && layer.deliver(0, 1.0, t)) ++spikes;
        layer.tick(t);
    }
    if (layer.synapse_evaluations() != 50) {
        std::println(stderr, "FAIL: evaluations must equal spike count ({}), got {}",
                     50, layer.synapse_evaluations());
        return 1;
    }
    if (spikes == 0) { std::println(stderr, "FAIL: layer must fire on strong spikes"); return 1; }
    if (layer.synapse_evaluations() >= 1000 * 1000) {
        std::println(stderr, "FAIL: must be sub-quadratic"); return 1;
    }
    const std::uint64_t before = layer.synapse_evaluations();
    layer.tick(2000);
    if (layer.synapse_evaluations() != before) {
        std::println(stderr, "FAIL: silent ticks must not evaluate synapses"); return 1;
    }
    std::println("test_backbone OK ({} spikes, {} evals)", spikes, layer.synapse_evaluations());
    return 0;
}
