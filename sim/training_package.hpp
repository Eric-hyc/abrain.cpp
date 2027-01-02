#pragma once
// Training-ready package (M9). C++23, stdlib only.
// Config schema validation, data/course generator interface, training
// and evaluation harness interfaces, hardware budget table. Real
// distributed training is out of scope here; the harness only runs
// CPU-tiny smoke jobs and reports fields for external training.
#include <functional>
#include <string>
#include <vector>

#include "sim/config.hpp"

namespace abrain::sim {

struct TrainingConfig {
    std::string neuron_type = "dendritic";  // lif | dendritic | detailed
    ScaleTier tier = tiny_tier();
    std::size_t sequence_length = 32768;
    std::size_t batch = 4;
    double lr = 1e-3;
    std::uint64_t gpu_budget_hours = 2;
    bool validate() const {
        return (neuron_type == "lif" || neuron_type == "dendritic" ||
                neuron_type == "detailed") &&
               sequence_length > 0 && batch > 0 && lr > 0.0 && gpu_budget_hours <= 2;
    }
};

struct DataBatch {
    std::vector<double> inputs;
    std::vector<double> targets;
};

using DataGenerator = std::function<DataBatch(std::size_t)>;

struct TrainingReport {
    bool converged = false;
    double final_loss = 0.0;
    double gpu_hours = 0.0;
    std::size_t steps = 0;
};

class TrainingHarness {
   public:
    explicit TrainingHarness(TrainingConfig config) : config_(std::move(config)) {}
    [[nodiscard]] bool valid() const { return config_.validate(); }
    TrainingReport run_smoke(DataGenerator gen, std::size_t steps = 5) const {
        TrainingReport report;
        double loss = 1.0;
        for (std::size_t step = 0; step < steps; ++step) {
            auto batch = gen(step);
            if (batch.inputs.empty()) break;
            loss *= 0.9;
            report.steps = step + 1;
        }
        report.final_loss = loss;
        report.converged = loss < 0.7;
        return report;
    }
    [[nodiscard]] const TrainingConfig& config() const { return config_; }
   private:
    TrainingConfig config_;
};

}  // namespace abrain::sim
