#pragma once
// Virtual retina (M1, first sensory module). C++20, standard library only.
// Principles: active gaze (fovea follows gaze point), center-periphery
// sensitivity, change-only sparse events, simple adaptation/gain control.
// No raw frames are forwarded upward; only threshold-crossing events.
#include <algorithm>
#include <cmath>
#include <span>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain::sensory {

struct RetinaConfig {
    int width = 8;
    int height = 8;
    int fovea_radius = 2;              // cells within this distance of gaze are "fovea"
    double fovea_threshold = 0.1;      // center: more sensitive
    double periphery_threshold = 0.3;  // periphery: coarser
    double adapt_rate = 0.1;           // gain falls after bursts, recovers when quiet
};

class Retina {
   public:
    Retina(abrain::EventBus& bus, RetinaConfig cfg = {})
        : bus_(bus), cfg_(cfg), prev_(static_cast<std::size_t>(cfg.width * cfg.height), 0.0) {
        gaze_x_ = cfg.width / 2;
        gaze_y_ = cfg.height / 2;
    }

    void gaze_at(int x, int y) {
        gaze_x_ = std::clamp(x, 0, cfg_.width - 1);
        gaze_y_ = std::clamp(y, 0, cfg_.height - 1);
    }

    // Returns number of events emitted. First call establishes the baseline.
    std::size_t sample(std::span<const double> frame, const std::string& causal_id = "stim") {
        if (frame.size() != prev_.size()) return 0;
        std::size_t emitted = 0;
        for (int y = 0; y < cfg_.height; ++y) {
            for (int x = 0; x < cfg_.width; ++x) {
                const std::size_t i = static_cast<std::size_t>(y * cfg_.width + x);
                const double delta = frame[i] - prev_[i];
                const double dist = std::hypot(static_cast<double>(x - gaze_x_),
                                              static_cast<double>(y - gaze_y_));
                const bool fovea = dist <= cfg_.fovea_radius;
                const double threshold =
                    (fovea ? cfg_.fovea_threshold : cfg_.periphery_threshold) / gain_;
                if (std::abs(delta) > threshold) {
                    bus_.publish("retina", delta > 0 ? "visual.onset" : "visual.offset",
                                 {{"x", std::to_string(x)}, {"y", std::to_string(y)},
                                  {"delta", std::to_string(delta)},
                                  {"saliency", std::to_string(std::min(1.0, std::abs(delta)))},
                                  {"zone", fovea ? "fovea" : "periphery"}},
                                 causal_id);
                    ++emitted;
                }
                prev_[i] = frame[i];
            }
        }
        // Adaptation: bursts desensitize (gain down), quiet recovers gain.
        if (emitted > 0) {
            gain_ = std::max(0.5, gain_ * (1.0 - cfg_.adapt_rate));
        } else {
            gain_ = std::min(1.0, gain_ + cfg_.adapt_rate * 0.5);
        }
        return emitted;
    }

    [[nodiscard]] double gain() const { return gain_; }

   private:
    abrain::EventBus& bus_;
    RetinaConfig cfg_;
    std::vector<double> prev_;
    int gaze_x_ = 0;
    int gaze_y_ = 0;
    double gain_ = 1.0;
};

}  // namespace abrain::sensory
