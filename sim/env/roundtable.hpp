#pragma once
// Roundtable minimal version (M7). C++23, stdlib only.
// 3-5 agents take turns in one shared room: each turn an agent acts,
// others observe (feeding their other-models) and social feedback is
// returned as a modulation signal. Attribution: self / other / env.
#include <string>
#include <vector>

#include "core/event_bus.hpp"
#include "core/modulation.hpp"

namespace abrain::sim {

enum class ActorKind { Self, Other, Environment };

struct Turn {
    std::string agent_id;
    std::string action;  // "look" / "listen" / "speak" / "draw"
    ActorKind attribution = ActorKind::Other;
    double social_feedback = 0.0;  // -1..1, becomes dopamine RPE
};

class Roundtable {
   public:
    explicit Roundtable(EventBus& bus) : bus_(bus) {}
    void join(const std::string& agent_id) { agents_.push_back(agent_id); }
    std::vector<Turn> run_round(const std::vector<std::string>& script) {
        std::vector<Turn> turns;
        for (std::size_t i = 0; i < agents_.size(); ++i) {
            Turn turn;
            turn.agent_id = agents_[i];
            turn.action = script.empty() ? "look" : script[i % script.size()];
            turn.attribution = ActorKind::Other;
            turn.social_feedback = 0.5;
            turns.push_back(turn);
            bus_.publish("roundtable", "turn",
                         {{"agent", turn.agent_id}, {"action", turn.action}},
                         turn.agent_id);
        }
        return turns;
    }
    static void apply_social_feedback(Neuromodulator& mod, double feedback) {
        mod.on_reward_prediction_error(feedback);
    }
    [[nodiscard]] const std::vector<std::string>& agents() const { return agents_; }
   private:
    EventBus& bus_;
    std::vector<std::string> agents_;
};

}  // namespace abrain::sim
