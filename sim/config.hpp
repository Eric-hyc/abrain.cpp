#pragma once
// Scale tiers (M9). 86B is a theoretical upper bound for estimation
// only - never a current acceptance criterion.
#include <cstdint>
#include <string>

namespace abrain::sim {

struct ScaleTier {
    std::string name;
    std::uint64_t neurons = 0;
    std::uint64_t synapses = 0;
    std::uint64_t memory_bytes = 0;
    bool runnable_here = false;
};

inline ScaleTier tiny_tier() {
    return {"tiny", 64, 1024, 1024ULL * 1024, true};
}
inline ScaleTier gpu_tier() {
    return {"single-gpu", 1000000ULL, 100000000ULL, 1024ULL * 1024 * 1024, false};
}
inline ScaleTier theoretical_tier() {
    return {"theoretical-86B", 10000000000ULL, 86000000000ULL, 0, false};
}

}  // namespace abrain::sim
