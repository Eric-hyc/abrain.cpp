#pragma once
// Virtual cochlea (M1). C++23, standard library only.
// Principles: time-frequency energy (not raw waveform), transient-only
// sparse events, binaural source direction, adaptation/gain control.
#include <algorithm>
#include <cmath>
#include <span>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain::sensory {

struct CochleaConfig {
    std::size_t bins = 8;
    double threshold = 0.2;
    double adapt_rate = 0.1;
};

class Cochlea {
   public:
    Cochlea(abrain::EventBus& bus, CochleaConfig cfg = {})
        : bus_(bus), cfg_(cfg), prev_l_(cfg.bins, 0.0), prev_r_(cfg.bins, 0.0) {}
    std::size_t sample(std::span<const double> left, std::span<const double> right,
                       const std::string& causal_id = "stim") {
        if (left.size() != cfg_.bins || right.size() != cfg_.bins) return 0;
        std::size_t emitted = 0;
        for (std::size_t b = 0; b < cfg_.bins; ++b) {
            const double dl = left[b] - prev_l_[b];
            const double dr = right[b] - prev_r_[b];
            const double delta = std::max(std::abs(dl), std::abs(dr));
            if (delta > cfg_.threshold / gain_) {
                const double denom = left[b] + right[b];
                const double azimuth = denom > 0 ? (right[b] - left[b]) / denom : 0.0;
                bus_.publish("cochlea", (dl > 0 || dr > 0) ? "audio.onset" : "audio.offset",
                             {{"bin", std::to_string(b)}, {"delta", std::to_string(delta)},
                              {"azimuth", std::to_string(azimuth)},
                              {"saliency", std::to_string(std::min(1.0, delta))}},
                             causal_id);
                ++emitted;
            }
            prev_l_[b] = left[b];
            prev_r_[b] = right[b];
        }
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
    CochleaConfig cfg_;
    std::vector<double> prev_l_;
    std::vector<double> prev_r_;
    double gain_ = 1.0;
};

}  // namespace abrain::sensory
