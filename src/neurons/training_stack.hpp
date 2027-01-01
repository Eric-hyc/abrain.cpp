#pragma once
// Training stack (M8.3). C++23, stdlib only.
// CI runs only smoke jobs. Large-scale pretraining goes to a cluster
// queue behind the same Job interface (no distributed code here yet).
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace abrain::neurons {

struct TrainJob {
    std::string id;
    std::string objective;
    std::size_t sequence_length = 0;
    std::size_t replicas = 1;
    bool smoke = false;
};

struct JobResult {
    std::string id;
    bool done = false;
    double final_loss = 0.0;
};

class LocalExecutor {
   public:
    using LossFn = std::function<double(std::int64_t step)>;
    JobResult run(const TrainJob& job, const LossFn& loss_fn, std::int64_t steps = 10) {
        double loss = 0.0;
        for (std::int64_t step = 0; step < steps; ++step) loss = loss_fn(step);
        return {job.id, true, loss};
    }
};

class ClusterQueue {
   public:
    void submit(const TrainJob& job) { pending_.push_back(job); ++submitted_; }
    [[nodiscard]] std::size_t pending() const { return pending_.size(); }
    [[nodiscard]] std::size_t submitted() const { return submitted_; }
    static bool is_ci_smoke_only(const TrainJob& job) { return job.smoke; }
   private:
    std::vector<TrainJob> pending_;
    std::size_t submitted_ = 0;
};

}  // namespace abrain::neurons
