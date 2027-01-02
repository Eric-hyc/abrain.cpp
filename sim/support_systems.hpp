#pragma once
// Support systems (M9): glia + neurovascular coupling. C++23, stdlib.
// Glia buffer extracellular potassium and modulate neuronal thresholds;
// local activity drives blood flow (oxygen/glucose supply), which in
// turn supports firing. No touch/skin sensing anywhere.
#include <algorithm>

namespace abrain::sim {

class Glia {
   public:
    double threshold_shift() const { return 0.2 * k_load_; }
    void absorb(double activity) { k_load_ = std::clamp(k_load_ + 0.1 * activity, 0.0, 1.0); }
    void homeostatic_tick() { k_load_ *= 0.9; }
    [[nodiscard]] double k_load() const { return k_load_; }
   private:
    double k_load_ = 0.0;
};

class Neurovascular {
   public:
    void demand(double activity) { supply_ = std::clamp(supply_ + 0.2 * activity, 0.0, 1.0); }
    void homeostatic_tick() { supply_ *= 0.95; }
    [[nodiscard]] double firing_gain() const { return 0.8 + 0.4 * supply_; }
    [[nodiscard]] double supply() const { return supply_; }
   private:
    double supply_ = 0.5;
};

}  // namespace abrain::sim
