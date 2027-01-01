#include <print>

#include "core/modulation.hpp"
#include "core/plasticity.hpp"

using namespace abrain;

int main() {
    ThreeFactorSynapse syn;
    syn.observe_pairing("s1", 1, 2);
    if (syn.apply_modulation("s1", 0.0) != 0.0 || syn.weight("s1") != 0.0) {
        std::println(stderr, "FAIL: no modulation must not consolidate"); return 1;
    }
    syn.observe_pairing("s1", 1, 2);
    if (syn.apply_modulation("s1", 1.0) <= 0.0 || syn.weight("s1") <= 0.0) {
        std::println(stderr, "FAIL: pre->post + RPE must potentiate"); return 1;
    }
    syn.observe_pairing("s2", 5, 4);
    if (syn.apply_modulation("s2", 1.0) >= 0.0 || syn.weight("s2") >= 0.0) {
        std::println(stderr, "FAIL: post->pre + RPE must depress"); return 1;
    }
    Neuromodulator nm;
    const double base_lr = nm.learning_rate(0.3);
    nm.on_reward_prediction_error(1.0);
    if (nm.learning_rate(0.3) <= base_lr || nm.modulatory_signal() != 1.0) {
        std::println(stderr, "FAIL: dopamine must raise learning rate"); return 1;
    }
    nm.on_novelty(0.9);
    if (!nm.plasticity_open(0.3)) {
        std::println(stderr, "FAIL: novelty must open plasticity window"); return 1;
    }
    std::println("test_plasticity OK");
    return 0;
}
