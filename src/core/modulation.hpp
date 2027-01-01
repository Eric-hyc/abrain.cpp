#pragma once
// Virtual neuromodulation, three independent channels (research notes).
// C++23, standard library only.
//  1) dopamine: reward prediction error (RPE) -> gates three-factor learning
//  2) acetylcholine: attention / novelty -> gates which events enter plasticity
//  3) noradrenaline: arousal / gain -> gates thresholds and overall speed
// Channels never rewrite memory content directly; they only gate.
#include <algorithm>

namespace abrain {

struct NeuromodState {
    double dopamine = 0.0;
    double acetylcholine = 0.5;
    double noradrenaline = 0.5;
};

class Neuromodulator {
   public:
    [[nodiscard]] double effective_threshold(double base) const {
        return base * (1.0 - 0.5 * state_.noradrenaline) *
               (1.0 - 0.3 * state_.acetylcholine);
    }
    [[nodiscard]] double learning_rate(double base) const {
        return base * (0.5 + state_.acetylcholine) *
               (0.5 + 0.5 * state_.noradrenaline) * (1.0 + 0.5 * state_.dopamine);
    }
    [[nodiscard]] double modulatory_signal() const { return state_.dopamine; }
    [[nodiscard]] bool plasticity_open(double gate = 0.3) const {
        return state_.acetylcholine >= gate;
    }
    void on_reward_prediction_error(double rpe) {
        state_.dopamine = std::clamp(rpe, -1.0, 1.0);
    }
    void on_novelty(double amount) {
        state_.acetylcholine = std::clamp(state_.acetylcholine + amount, 0.0, 1.0);
    }
    void set_arousal(double value) {
        state_.noradrenaline = std::clamp(value, 0.0, 1.0);
    }
    void tick() {
        state_.dopamine *= 0.8;
        state_.acetylcholine = std::max(0.3, state_.acetylcholine * 0.9);
        state_.noradrenaline = std::max(0.3, state_.noradrenaline * 0.95);
    }
    [[nodiscard]] const NeuromodState& state() const { return state_; }
   private:
    NeuromodState state_;
};

}  // namespace abrain
