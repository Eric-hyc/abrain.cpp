#pragma once
// Three-factor plasticity (research notes: STDP + neuromodulation).
// C++23, standard library only. dw = eligibility_trace * modulatory_signal.
// Eligibility trace is set by pre/post timing (pre before post -> +,
// post before pre -> -, magnitude decays with |dt|); without a
// modulatory (dopamine-like) signal, nothing consolidates.
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <utility>

namespace abrain {

struct PlasticityConfig {
    double tau = 10.0;
    double max_step = 0.1;
};

class ThreeFactorSynapse {
   public:
    explicit ThreeFactorSynapse(PlasticityConfig cfg = {}) : cfg_(cfg) {}
    void observe_pairing(const std::string& key, std::int64_t t_pre, std::int64_t t_post) {
        const double dt = static_cast<double>(t_post - t_pre);
        const double sign = dt >= 0 ? 1.0 : -1.0;
        traces_[key] = sign * std::exp(-std::abs(dt) / cfg_.tau);
    }
    double apply_modulation(const std::string& key, double modulatory) {
        auto it = traces_.find(key);
        if (it == traces_.end() || modulatory == 0.0) return 0.0;
        const double dw = std::clamp(it->second * modulatory, -cfg_.max_step, cfg_.max_step);
        weights_[key] += dw;
        traces_.erase(it);
        return dw;
    }
    void decay(std::int64_t ticks) {
        const double f = std::exp(-static_cast<double>(ticks) / cfg_.tau);
        for (auto& [key, trace] : traces_) trace *= f;
    }
    [[nodiscard]] double weight(const std::string& key) const {
        auto it = weights_.find(key);
        return it == weights_.end() ? 0.0 : it->second;
    }
   private:
    PlasticityConfig cfg_;
    std::map<std::string, double> traces_;
    std::map<std::string, double> weights_;
};

}  // namespace abrain
