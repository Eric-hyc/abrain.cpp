#pragma once
// Self-generated curriculum (M6.2). C++23, stdlib only.
// Deterministic, reproducible task selection: pick the task with the
// highest score = prediction error + uncertainty + unmastered bonus.
// No randomness: same history -> same next task.
#include <algorithm>
#include <string>
#include <vector>

namespace abrain {

struct CurriculumTask {
    std::string name;
    double prediction_error = 0.0;
    double uncertainty = 0.0;
    bool mastered = false;
};

class Curriculum {
   public:
    void add(CurriculumTask task) { tasks_.push_back(std::move(task)); }
    void mark_done(const std::string& name, double error_after, double uncertainty_after) {
        for (auto& t : tasks_) {
            if (t.name == name) {
                t.prediction_error = error_after;
                t.uncertainty = uncertainty_after;
                t.mastered = error_after < 0.1 && uncertainty_after < 0.2;
            }
        }
    }
    [[nodiscard]] const CurriculumTask* next_task() const {
        const CurriculumTask* best = nullptr;
        double best_score = -1.0;
        for (const auto& t : tasks_) {
            if (t.mastered) continue;
            const double score = t.prediction_error + t.uncertainty + 0.5;
            if (score > best_score) { best_score = score; best = &t; }
        }
        return best;
    }
   private:
    std::vector<CurriculumTask> tasks_;
};

}  // namespace abrain
