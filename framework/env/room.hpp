#pragma once
// Virtual room placeholder (M0: interface only, no behaviour).
#include <string>
#include <vector>

namespace abrain::sim {

struct Room {
    std::vector<std::string> stimuli;
    [[nodiscard]] bool present(const std::string& name) const {
        for (const auto& s : stimuli) if (s == name) return true;
        return false;
    }
};

}  // namespace abrain::sim
