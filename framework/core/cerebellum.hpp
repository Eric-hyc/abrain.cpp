#pragma once
// Cerebellar forward model (research notes). C++23, standard library only.
// Given an efference copy (action) and current state, predict the sensory
// consequence; compare with actual feedback and correct locally.
// Linear model: predicted = bias + w * action + v * state. Only the
// weights are learned (a bias term would double-count the same error).
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

struct ForwardModelConfig {
    double learn_rate = 0.2;
    double error_threshold = 0.1;
};

class ForwardModel {
   public:
    ForwardModel(EventBus& bus, ForwardModelConfig cfg = {}) : bus_(bus), cfg_(cfg) {}
    [[nodiscard]] double predict(double action, double state) const {
        return bias_ + w_action_ * action + w_state_ * state;
    }
    double observe(double action, double state, double actual,
                   const std::string& causal_id = "stim") {
        const double predicted = predict(action, state);
        const double error = actual - predicted;
        w_action_ += cfg_.learn_rate * error * action;
        w_state_ += cfg_.learn_rate * error * state;
        if (std::abs(error) > cfg_.error_threshold) {
            bus_.publish("cerebellum", "forward.error",
                         {{"predicted", std::to_string(predicted)},
                          {"actual", std::to_string(actual)},
                          {"error", std::to_string(error)}},
                         causal_id);
        }
        return error;
    }
   private:
    EventBus& bus_;
    ForwardModelConfig cfg_;
    double w_action_ = 0.0;
    double w_state_ = 0.0;
    double bias_ = 0.0;
};

}  // namespace abrain
