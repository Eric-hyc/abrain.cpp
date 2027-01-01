#include <print>

#include "neurons/neuron.hpp"

using namespace abrain::neurons;

int main() {
    LIFNeuron lif("lif");
    if (lif.step(0.5, 0)) { std::println(stderr, "FAIL: LIF must not spike yet"); return 1; }
    if (!lif.step(0.6, 1)) { std::println(stderr, "FAIL: LIF must spike on strong input"); return 1; }
    if (lif.step(1.0, 2)) { std::println(stderr, "FAIL: refractory must block"); return 1; }
    DendriticNeuron dend("dend", 2);
    if (dend.step_branches({0.4, 0.4}, 0)) {
        std::println(stderr, "FAIL: sub-plateau branches must not fire"); return 1;
    }
    if (!dend.step_branches({0.6, 0.4}, 1)) {
        std::println(stderr, "FAIL: plateau boost must fire soma"); return 1;
    }
    if (dend.threshold() <= 1.0) {
        std::println(stderr, "FAIL: threshold must adapt after firing"); return 1;
    }
    Synapse syn;
    syn.on_pre();
    syn.on_post();
    if (syn.apply_modulation(0.0) != 0.0 || syn.weight != 0.0) {
        std::println(stderr, "FAIL: no modulation must not change weight"); return 1;
    }
    syn.on_pre();
    syn.on_post();
    if (syn.apply_modulation(1.0) <= 0.0) {
        std::println(stderr, "FAIL: modulation must consolidate eligibility"); return 1;
    }
    std::println("test_neurons OK");
    return 0;
}
