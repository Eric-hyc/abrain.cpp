#include <print>

#include "sim/bpu.hpp"
#include "sim/external_training.hpp"

using namespace abrain::sim;

int main() {
    Bpu cpu(BpuBackend::Cpu);
    Bpu mock(BpuBackend::NeuromorphicMock);
    for (std::int64_t t = 0; t < 10; ++t) {
        cpu.deliver_spike(0, 1.0, t);
        mock.deliver_spike(0, 1.0, t);
    }
    if (cpu.stats().events_processed != 10 || mock.stats().events_processed != 10) {
        std::println(stderr, "FAIL: BPU backends must count events identically"); return 1;
    }
    if (!(mock.stats().estimated_energy_mj < cpu.stats().estimated_energy_mj)) {
        std::println(stderr, "FAIL: neuromorphic mock must be cheaper per event"); return 1;
    }
    ExperimentCard card{"exp-1", "abc123", "data-v1", 42, "single-gpu", 2.0, "ckpt-001"};
    if (!card.complete()) { std::println(stderr, "FAIL: experiment card must be complete"); return 1; }
    Checkpoint ckpt{"ckpt-001", "abrain-ckpt-v1", "abc123", 0.3};
    RegressionGate gate;
    if (!gate.accept(ckpt, {"m1_loop", "m9", "comprehensive"})) {
        std::println(stderr, "FAIL: valid checkpoint must pass the gate"); return 1;
    }
    if (gate.accept(ckpt, {"m1_loop"})) {
        std::println(stderr, "FAIL: incomplete regression must be rejected"); return 1;
    }
    EvalReport eval;
    eval.event_sparsity = 0.9;
    eval.self_attribution_accuracy = 0.8;
    if (!eval.pass()) { std::println(stderr, "FAIL: eval report must pass"); return 1; }
    std::println("test_m10_m11 OK");
    return 0;
}
