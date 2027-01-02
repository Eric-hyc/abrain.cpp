#pragma once
// External training protocol (M10, pragmatic). C++23, stdlib only.
// We do not train at scale here. External partners train; we own the
// protocol: experiment cards, one checkpoint format, training/eval
// reports, and a regression gate on re-import.
#include <string>
#include <vector>

namespace abrain::sim {

struct ExperimentCard {
    std::string id;
    std::string commit;
    std::string data_version;
    std::uint64_t seed = 0;
    std::string tier;
    double gpu_hours_budget = 0.0;
    std::string expected_checkpoint;
    bool complete() const {
        return !id.empty() && !commit.empty() && !data_version.empty() &&
               !tier.empty() && !expected_checkpoint.empty();
    }
};

struct Checkpoint {
    std::string id;
    std::string format = "abrain-ckpt-v1";
    std::string source_commit;
    double final_loss = 0.0;
    bool valid() const {
        return format == "abrain-ckpt-v1" && !id.empty() && !source_commit.empty();
    }
};

struct EvalReport {
    double long_sequence_latency_ms = 0.0;
    double memory_bytes = 0.0;
    double event_sparsity = 0.0;
    std::uint64_t synapse_evaluations = 0;
    double self_attribution_accuracy = 0.0;
    bool pass() const { return event_sparsity > 0.0 && self_attribution_accuracy > 0.5; }
};

struct RegressionGate {
    std::vector<std::string> required_suites = {"m1_loop", "m9", "comprehensive"};
    bool accept(const Checkpoint& ckpt, const std::vector<std::string>& passed_suites) const {
        if (!ckpt.valid()) return false;
        for (const auto& suite : required_suites) {
            bool found = false;
            for (const auto& p : passed_suites) if (p == suite) found = true;
            if (!found) return false;
        }
        return true;
    }
};

}  // namespace abrain::sim
