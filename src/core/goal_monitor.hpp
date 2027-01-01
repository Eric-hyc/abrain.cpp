#pragma once
// Goal self-monitoring (M6.3). C++23, stdlib only.
// Tracks progress, completion and failure rate per goal. On high
// failure it advises switching strategy / asking for help; on
// completion it advises moving to the next goal.
#include <string>
#include <vector>

namespace abrain {

enum class GoalAdvice { Continue, AdjustStrategy, AskForHelp, NextGoal };

class GoalMonitor {
   public:
    explicit GoalMonitor(double failure_threshold = 0.5) : threshold_(failure_threshold) {}
    void set_goal(const std::string& goal, int total_steps) {
        current_ = goal;
        total_ = total_steps;
        done_ = 0;
        failures_ = 0;
        attempts_ = 0;
    }
    void report_step(bool success) {
        ++attempts_;
        if (success) ++done_; else ++failures_;
    }
    [[nodiscard]] double completion() const {
        return total_ == 0 ? 0.0 : static_cast<double>(done_) / static_cast<double>(total_);
    }
    [[nodiscard]] double failure_rate() const {
        return attempts_ == 0 ? 0.0 : static_cast<double>(failures_) / static_cast<double>(attempts_);
    }
    [[nodiscard]] GoalAdvice advise() const {
        if (total_ > 0 && done_ >= total_) return GoalAdvice::NextGoal;
        if (failure_rate() >= threshold_) return GoalAdvice::AskForHelp;
        if (failure_rate() >= threshold_ / 2.0) return GoalAdvice::AdjustStrategy;
        return GoalAdvice::Continue;
    }
    [[nodiscard]] const std::string& current_goal() const { return current_; }
   private:
    double threshold_;
    std::string current_;
    int total_ = 0;
    int done_ = 0;
    int failures_ = 0;
    int attempts_ = 0;
};

}  // namespace abrain
