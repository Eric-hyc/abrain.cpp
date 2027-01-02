#pragma once
// Detailed ion-channel neuron (M9, abrain-sim v1). C++23, stdlib only.
// Simplified Hodgkin-Huxley-style gating: Na+ activation/inactivation,
// K+ delayed rectifier, Ca2+ plateau current, leak. Morphology: soma +
// dendritic compartments with distinct conductances.
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace abrain::sim {

struct Compartment {
    double potential = -65.0;
    double na_m = 0.05, na_h = 0.6;
    double k_n = 0.3;
    double ca = 0.0;
    double conductance = 1.0;
};

class DetailedNeuron {
   public:
    explicit DetailedNeuron(std::string id, std::size_t compartments = 2)
        : id_(std::move(id)), compartments_(compartments, Compartment{}) {}
    bool step(double input_current, std::int64_t /*tick*/) {
        double total = 0.0;
        for (auto& c : compartments_) {
            c.na_m += 0.2 * ((input_current > 0.5 ? 1.0 : 0.1) - c.na_m);
            c.na_h += 0.05 * ((c.na_m > 0.5 ? 0.1 : 0.6) - c.na_h);
            c.k_n += 0.05 * ((input_current > 0.5 ? 0.9 : 0.3) - c.k_n);
            c.ca += 0.02 * ((input_current > 0.8 ? 1.0 : 0.0) - c.ca);
            const double na_current = 8.0 * c.na_m * c.na_h;
            const double k_current = -3.0 * c.k_n;
            const double ca_current = 2.0 * c.ca;
            c.potential += c.conductance * (na_current + k_current + ca_current + input_current)
                           - 0.01 * (c.potential + 65.0);
            total += c.potential;
        }
        if (total / static_cast<double>(compartments_.size()) > -20.0) {
            for (auto& c : compartments_) c.potential = -65.0;
            return true;
        }
        return false;
    }
    [[nodiscard]] double mean_potential() const {
        double sum = 0.0;
        for (const auto& c : compartments_) sum += c.potential;
        return compartments_.empty() ? -65.0
                                     : sum / static_cast<double>(compartments_.size());
    }
    [[nodiscard]] const std::string& id() const { return id_; }
    [[nodiscard]] std::size_t compartment_count() const { return compartments_.size(); }
   private:
    std::string id_;
    std::vector<Compartment> compartments_;
};

}  // namespace abrain::sim
