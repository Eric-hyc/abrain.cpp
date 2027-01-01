#pragma once
// Self-supervised pretraining objectives (M8.4). C++23, stdlib only.
// NOT text next-token prediction. All objectives come from spike/event
// streams and the agent's own experience:
//  1) masked spike prediction, 2) next-event prediction,
//  3) audio-visual alignment, 4) roundtable interaction prediction
//     (same NextEventObjective over turn kinds), 5) self-action
//     consequence prediction (ForwardModel error, core/cerebellum.hpp).
#include <cmath>
#include <string>
#include <vector>

namespace abrain::neurons {

class MaskedSpikeObjective {
   public:
    double train(const std::vector<double>& inputs, const std::vector<double>& targets) {
        double loss = 0.0;
        for (std::size_t i = 0; i < inputs.size() && i < targets.size(); ++i) {
            prediction_ += 0.1 * (targets[i] - prediction_);
            loss += (targets[i] - prediction_) * (targets[i] - prediction_);
        }
        return inputs.empty() ? 0.0 : loss / static_cast<double>(inputs.size());
    }
    [[nodiscard]] double predict() const { return prediction_; }
   private:
    double prediction_ = 0.0;
};

class NextEventObjective {
   public:
    void observe(const std::string& kind) { history_.push_back(kind); }
    [[nodiscard]] std::string predict_next() const {
        if (history_.empty()) return "none";
        std::string best = history_.back();
        std::size_t best_count = 0;
        for (const auto& candidate : {"visual.onset", "audio.onset", "action.done"}) {
            std::size_t count = 0;
            for (const auto& h : history_) if (h == candidate) ++count;
            if (count > best_count) { best_count = count; best = candidate; }
        }
        return best;
    }
    [[nodiscard]] double loss(const std::string& actual) const {
        return predict_next() == actual ? 0.0 : 1.0;
    }
   private:
    std::vector<std::string> history_;
};

inline double alignment_loss(double visual_energy, double audio_energy) {
    return std::abs(visual_energy - audio_energy);
}

}  // namespace abrain::neurons
