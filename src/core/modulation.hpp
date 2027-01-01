#pragma once
// Virtual neuromodulation (brain refactor). C++23, standard library only.
// Global state only: arousal / novelty / reward. It gates thresholds and
// learning rates; it never rewrites memory content directly.
#include <algorithm>

namespace abrain {

struct NeuromodState {
    double arousal = 0.5;
    double novelty = 0.0;
    double reward = 0.0;
};

class Neuromodulator {
   public:
    [[nodiscard]] double effective_threshold(double base) const {
        return base * (1.0 - 0.5 * state_.arousal);
    }
    [[nodiscard]] double learning_rate(double base) const {
        return base * (0.5 + state_.novelty + 0.5 * std::max(0.0, state_.reward));
    }
    void on_surprise(double amount) {
        state_.novelty = std::clamp(state_.novelty + amount, 0.0, 1.0);
    }
    void on_reward(double value) { state_.reward = std::clamp(value, -1.0, 1.0); }
    void tick() { state_.novelty *= 0.8; state_.reward *= 0.8; }
    [[nodiscard]] const NeuromodState& state() const { return state_; }
   private:
    NeuromodState state_;
};

}  // namespace abrain
