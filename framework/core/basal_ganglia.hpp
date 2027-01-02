#pragma once
// Basal ganglia, three pathways (research notes). C++23, stdlib only.
// Default state is global inhibition. Direct pathway releases the winner
// (disinhibition), indirect suppresses rivals, hyperdirect is a fast
// global brake that aborts the next selection.
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain {

struct Candidate {
    std::string action;
    double bid = 0.0;
};

class BasalGanglia {
   public:
    explicit BasalGanglia(EventBus& bus) : bus_(bus) {}
    std::optional<std::string> select(const std::vector<Candidate>& candidates) {
        if (brake_) {
            brake_ = false;
            bus_.publish("basal_ganglia", "action.aborted", {}, "brake");
            return std::nullopt;
        }
        const Candidate* winner = nullptr;
        for (const auto& c : candidates) if (!winner || c.bid > winner->bid) winner = &c;
        if (!winner) return std::nullopt;
        for (const auto& c : candidates) {
            bus_.publish("basal_ganglia", c.action == winner->action ? "action.released"
                                                                    : "action.suppressed",
                         {{"action", c.action}, {"bid", std::to_string(c.bid)}}, "select");
        }
        return winner->action;
    }
    void brake() { brake_ = true; }
   private:
    EventBus& bus_;
    bool brake_ = false;
};

}  // namespace abrain
