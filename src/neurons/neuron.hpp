#pragma once
// Bionic neuron layer (M8.1). C++23, standard library only.
// NOT a scalar activation function: a dynamical system with membrane
// potential, dendritic compartments, spike events, refractory period,
// adaptive threshold and local plasticity. Two implementations behind
// one interface: LIFNeuron (baseline) and DendriticNeuron.
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain::neurons {

struct Spike {
    std::int64_t tick = 0;
    std::string neuron_id;
};

class Neuron {
   public:
    virtual ~Neuron() = default;
    virtual bool step(double input, std::int64_t tick) = 0;
    [[nodiscard]] virtual double membrane() const = 0;
    [[nodiscard]] virtual double threshold() const = 0;
    [[nodiscard]] virtual const std::string& id() const = 0;
    [[nodiscard]] virtual double surrogate_derivative(double membrane) const = 0;
};

class LIFNeuron final : public Neuron {
   public:
    explicit LIFNeuron(std::string id, double threshold = 1.0, std::int64_t refractory = 2)
        : id_(std::move(id)), threshold_(threshold), refractory_(refractory) {}
    bool step(double input, std::int64_t tick) override {
        if (tick < refractory_until_) return false;
        v_ += input - 0.1 * v_;
        if (v_ >= threshold_) {
            v_ = 0.0;
            refractory_until_ = tick + refractory_;
            return true;
        }
        return false;
    }
    [[nodiscard]] double membrane() const override { return v_; }
    [[nodiscard]] double threshold() const override { return threshold_; }
    [[nodiscard]] const std::string& id() const override { return id_; }
    [[nodiscard]] double surrogate_derivative(double membrane) const override {
        return std::exp(-std::abs(membrane - threshold_) * 4.0);
    }
   private:
    std::string id_;
    double v_ = 0.0;
    double threshold_;
    std::int64_t refractory_ = 2;
    std::int64_t refractory_until_ = -1;
};

class DendriticNeuron final : public Neuron {
   public:
    explicit DendriticNeuron(std::string id, std::size_t branches = 2)
        : id_(std::move(id)), branch_v_(branches, 0.0) {}
    bool step_branches(const std::vector<double>& input, std::int64_t tick) {
        if (tick < refractory_until_) return false;
        double somatic = 0.0;
        for (std::size_t b = 0; b < branch_v_.size() && b < input.size(); ++b) {
            branch_v_[b] += input[b] - 0.15 * branch_v_[b];
            double contribution = branch_v_[b];
            if (branch_v_[b] > plateau_threshold_) contribution += plateau_boost_;
            somatic += contribution;
        }
        v_ = somatic;
        if (v_ >= threshold_) {
            v_ = 0.0;
            threshold_ += adaptation_;
            refractory_until_ = tick + refractory_;
            return true;
        }
        return false;
    }
    bool step(double input, std::int64_t tick) override {
        return step_branches(std::vector<double>(branch_v_.size(), input), tick);
    }
    [[nodiscard]] double membrane() const override { return v_; }
    [[nodiscard]] double threshold() const override { return threshold_; }
    [[nodiscard]] const std::string& id() const override { return id_; }
    [[nodiscard]] double surrogate_derivative(double membrane) const override {
        return std::exp(-std::abs(membrane - threshold_) * 4.0);
    }
   private:
    std::string id_;
    std::vector<double> branch_v_;
    double v_ = 0.0;
    double threshold_ = 1.0;
    double plateau_threshold_ = 0.5;
    double plateau_boost_ = 0.6;
    double adaptation_ = 0.1;
    std::int64_t refractory_ = 2;
    std::int64_t refractory_until_ = -1;
};

struct Synapse {
    double weight = 0.0;
    std::int64_t delay = 0;
    double eligibility = 0.0;
    void on_pre() { eligibility += 1.0; }
    void on_post() { eligibility += 1.0; }
    double apply_modulation(double modulatory, double max_step = 0.1) {
        const double dw = std::clamp(eligibility * modulatory, -max_step, max_step);
        weight += dw;
        eligibility = 0.0;
        return dw;
    }
};

}  // namespace abrain::neurons
