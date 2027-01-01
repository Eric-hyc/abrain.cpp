#include <cmath>
#include <print>
#include <vector>

#include "neurons/pretrain.hpp"
#include "neurons/training_stack.hpp"

using namespace abrain::neurons;

int main() {
    LocalExecutor executor;
    auto result = executor.run({"smoke-1", "masked_spike", 64, 1, true},
                               [](std::int64_t step) { return 1.0 / (1.0 + step); });
    if (!result.done || result.final_loss < 0.0 || result.final_loss > 1.0) {
        std::println(stderr, "FAIL: smoke job must finish with finite loss"); return 1;
    }
    ClusterQueue queue;
    queue.submit({"big-1", "masked_spike", 131072, 8, false});
    if (queue.pending() != 1 || queue.submitted() != 1 ||
        ClusterQueue::is_ci_smoke_only({"big-1", "masked_spike", 131072, 8, false})) {
        std::println(stderr, "FAIL: large jobs must queue, not run in CI"); return 1;
    }
    MaskedSpikeObjective masked;
    const double loss = masked.train(std::vector<double>(30, 1.0), std::vector<double>(30, 1.0));
    if (loss < 0.0 || std::abs(masked.predict() - 1.0) > 0.2) {
        std::println(stderr, "FAIL: masked prediction must converge toward target"); return 1;
    }
    NextEventObjective next;
    next.observe("visual.onset");
    next.observe("audio.onset");
    next.observe("visual.onset");
    if (next.predict_next() != "visual.onset" || next.loss("visual.onset") != 0.0 ||
        next.loss("audio.onset") != 1.0) {
        std::println(stderr, "FAIL: next-event objective must predict the frequent kind");
        return 1;
    }
    if (alignment_loss(0.5, 0.5) != 0.0 || alignment_loss(0.5, 0.9) <= 0.0) {
        std::println(stderr, "FAIL: alignment loss must measure mismatch"); return 1;
    }
    std::println("test_training_stack OK");
    return 0;
}
