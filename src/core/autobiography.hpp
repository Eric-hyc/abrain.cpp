#pragma once
// Autobiographical memory (M6.1). C++23, stdlib only.
// Episodes carry self-attribution: who did it, when, where, outcome,
// and the modulation state at the time. Append-only: new experiences
// never overwrite old ones.
#include <cstdint>
#include <string>
#include <vector>

#include "core/modulation.hpp"

namespace abrain {

struct AutobiographicalEpisode {
    std::string actor;    // "self" or an other id
    std::string action;
    std::string place;
    std::string outcome;
    std::int64_t tick = 0;
    NeuromodState modulation;
};

class Autobiography {
   public:
    void record(const AutobiographicalEpisode& episode) { episodes_.push_back(episode); }
    [[nodiscard]] std::vector<AutobiographicalEpisode> recall_by_actor(
        const std::string& actor) const {
        std::vector<AutobiographicalEpisode> out;
        for (const auto& e : episodes_) if (e.actor == actor) out.push_back(e);
        return out;
    }
    [[nodiscard]] std::vector<std::string> narrate_self() const {
        std::vector<std::string> lines;
        for (const auto& e : episodes_) {
            if (e.actor == "self") {
                lines.push_back("I did " + e.action + " at " + e.place + " (" + e.outcome + ")");
            }
        }
        return lines;
    }
    [[nodiscard]] std::size_t size() const { return episodes_.size(); }
   private:
    std::vector<AutobiographicalEpisode> episodes_;
};

}  // namespace abrain
