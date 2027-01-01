#pragma once
// Predictive cortex (brain refactor). C++23, standard library only.
// Each channel predicts its next input from the last observed value.
// Only prediction ERROR is sent upward (error.*); the prediction itself
// is learned locally from residuals (prediction += lr * residual).
#include <algorithm>
#include <cmath>
#include <map>
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

struct CortexConfig {
    double error_threshold = 0.15;
    double learn_rate = 0.3;
};

class PredictiveCortex {
   public:
    PredictiveCortex(EventBus& bus, CortexConfig cfg = {}) : bus_(bus), cfg_(cfg) {}
    double observe(const std::string& channel, double observed, const std::string& causal_id = "stim") {
        const double predicted = predicted_[channel];
        const double residual = observed - predicted;
        predicted_[channel] = predicted + cfg_.learn_rate * residual;
        if (std::abs(residual) > cfg_.error_threshold) {
            bus_.publish("cortex", "error." + channel,
                         {{"predicted", std::to_string(predicted)},
                          {"observed", std::to_string(observed)},
                          {"residual", std::to_string(residual)},
                          {"saliency", std::to_string(std::min(1.0, std::abs(residual))) }},
                         causal_id);
        }
        return residual;
    }
    [[nodiscard]] double predict(const std::string& channel) const {
        auto it = predicted_.find(channel);
        return it == predicted_.end() ? 0.0 : it->second;
    }
   private:
    EventBus& bus_;
    CortexConfig cfg_;
    std::map<std::string, double> predicted_;
};

}  // namespace abrain
