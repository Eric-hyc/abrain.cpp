#pragma once
// BPU - Brain Processing Unit (M10). C++23, stdlib only.
// Neuromorphic hardware abstraction: event-driven, sparse, low-power.
// Backends: CPU / GPU / FPGA / neuromorphic mock. The same spike
// stream runs on all of them; only the cost model differs.
#include <cstdint>
#include <string>
#include <vector>

namespace abrain::sim {

enum class BpuBackend { Cpu, Gpu, Fpga, NeuromorphicMock };

struct BpuStats {
    std::uint64_t events_processed = 0;
    std::uint64_t synapse_evaluations = 0;
    double estimated_energy_mj = 0.0;
    double estimated_latency_ms = 0.0;
};

class Bpu {
   public:
    explicit Bpu(BpuBackend backend) : backend_(backend) {}
    void deliver_spike(std::size_t target, double current, std::int64_t tick) {
        ++stats_.events_processed;
        ++stats_.synapse_evaluations;
        stats_.estimated_energy_mj += energy_per_event();
        stats_.estimated_latency_ms += latency_per_event();
        (void)target; (void)current; (void)tick;
    }
    void tick(std::int64_t /*tick*/) {}
    [[nodiscard]] BpuBackend backend() const { return backend_; }
    [[nodiscard]] const BpuStats& stats() const { return stats_; }
    [[nodiscard]] static const char* backend_name(BpuBackend b) {
        switch (b) {
            case BpuBackend::Cpu: return "cpu";
            case BpuBackend::Gpu: return "gpu";
            case BpuBackend::Fpga: return "fpga";
            case BpuBackend::NeuromorphicMock: return "neuromorphic-mock";
        }
        return "cpu";
    }
   private:
    [[nodiscard]] double energy_per_event() const {
        switch (backend_) {
            case BpuBackend::NeuromorphicMock: return 0.001;
            case BpuBackend::Fpga: return 0.01;
            case BpuBackend::Gpu: return 0.05;
            case BpuBackend::Cpu: return 0.1;
        }
        return 0.1;
    }
    [[nodiscard]] double latency_per_event() const {
        switch (backend_) {
            case BpuBackend::NeuromorphicMock: return 0.001;
            case BpuBackend::Fpga: return 0.005;
            case BpuBackend::Gpu: return 0.01;
            case BpuBackend::Cpu: return 0.05;
        }
        return 0.05;
    }
    BpuBackend backend_;
    BpuStats stats_;
};

}  // namespace abrain::sim
