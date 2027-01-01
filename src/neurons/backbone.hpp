#pragma once
// Linear / near-linear spiking backbone (M8.2). C++23, stdlib only.
// Event-driven: synapses are evaluated only when an input spike arrives
// (never a dense all-pairs pass). Per-tick cost is O(active spikes),
// not O(sequence^2). State decays once per tick per neuron.
#include <cstdint>
#include <memory>
#include <vector>

#include "neurons/neuron.hpp"

namespace abrain::neurons {

class SpikingLayer {
   public:
    explicit SpikingLayer(std::size_t n_neurons) : neurons_(n_neurons) {
        for (std::size_t i = 0; i < n_neurons; ++i) {
            neurons_[i] = std::make_unique<LIFNeuron>("n" + std::to_string(i));
        }
    }
    bool deliver(std::size_t target, double input, std::int64_t tick) {
        if (target >= neurons_.size()) return false;
        ++synapse_evaluations_;
        return neurons_[target]->step(input, tick);
    }
    void tick(std::int64_t tick) {
        for (auto& n : neurons_) n->step(0.0, tick);
    }
    [[nodiscard]] std::uint64_t synapse_evaluations() const { return synapse_evaluations_; }
    [[nodiscard]] std::size_t size() const { return neurons_.size(); }
   private:
    std::vector<std::unique_ptr<Neuron>> neurons_;
    std::uint64_t synapse_evaluations_ = 0;
};

}  // namespace abrain::neurons
