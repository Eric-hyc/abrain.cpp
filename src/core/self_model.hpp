#pragma once
// Self model v0 (M5.2). C++23, standard library only.
// A testable self-model, NOT phenomenal consciousness: a state vector
// plus efference-copy attribution. Sensory feedback matching the
// predicted consequence of my own action is "self-caused"; mismatches
// trigger recheck behaviour (not just a report string).
#include <cmath>
#include <optional>
#include <string>

#include "core/event_bus.hpp"
#include "core/modulation.hpp"

namespace abrain {

struct SelfState {
    std::string current_goal;
    std::string attention_focus;
    int hand_x = 0;
    int hand_y = 0;
    std::string memory_source = "none";
    double confidence = 0.0;
    NeuromodState modulation;
};

class SelfModel {
   public:
    explicit SelfModel(EventBus& bus, Neuromodulator& mod) : bus_(bus), mod_(mod) {}
    void set_goal(const std::string& goal) { state_.current_goal = goal; }
    void set_attention(const std::string& focus) { state_.attention_focus = focus; }
    void set_hand(int x, int y) { state_.hand_x = x; state_.hand_y = y; }
    void note_memory_source(const std::string& source) { state_.memory_source = source; }
    void issue_action(const std::string& action, double predicted_consequence,
                      const std::string& causal_id) {
        pending_ = Pending{action, predicted_consequence, causal_id};
    }
    bool observe_feedback(double observed, double tolerance = 0.15) {
        if (!pending_) return false;
        const bool self_caused = std::abs(observed - pending_->predicted) <= tolerance;
        last_was_self_ = self_caused;
        last_action_ = pending_->action;
        state_.confidence = self_caused ? 0.9 : 0.3;
        bus_.publish("self", self_caused ? "self.caused" : "self.external",
                     {{"action", pending_->action}, {"observed", std::to_string(observed)}},
                     pending_->causal_id);
        pending_.reset();
        return self_caused;
    }
    // Recovery behaviour: external feedback -> re-check the world.
    bool needs_recheck() const { return !last_action_.empty() && !last_was_self_; }
    void recheck() {
        state_.current_goal = "recheck";
        state_.attention_focus = "visual";
        bus_.publish("self", "self.recheck", {}, "self");
    }
    [[nodiscard]] bool last_was_self() const { return last_was_self_; }
    [[nodiscard]] std::string report_what_did() const {
        return last_action_.empty() ? "nothing yet" : "I did: " + last_action_;
    }
    [[nodiscard]] SelfState state() const {
        SelfState snapshot = state_;
        snapshot.modulation = mod_.state();
        snapshot.confidence = state_.confidence;
        return snapshot;
    }
   private:
    struct Pending {
        std::string action;
        double predicted = 0.0;
        std::string causal_id;
    };
    EventBus& bus_;
    Neuromodulator& mod_;
    SelfState state_;
    std::optional<Pending> pending_;
    bool last_was_self_ = false;
    std::string last_action_;
};

}  // namespace abrain
