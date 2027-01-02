#pragma once
// Action selection (M1). C++23, standard library only.
// Basal-ganglia-like competition: candidates arrive via gated.forward;
// the highest-saliency candidate of the current tick wins when act()
// is called. One action per decision.
#include <optional>
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

class ActionSelection {
   public:
    explicit ActionSelection(EventBus& bus) : bus_(bus) {
        bus_.subscribe("gated.forward", [this](const Event& ev) { consider(ev); });
    }
    bool act() {
        if (!best_) return false;
        const Event ev = *best_;
        best_.reset();
        const std::string kind = payload_or(ev, "origin_kind", ev.kind);
        if (kind.rfind("visual.", 0) == 0) {
            bus_.publish("selector", "action.command",
                         {{"action", "gaze_to"}, {"x", payload_or(ev, "x", "0")},
                          {"y", payload_or(ev, "y", "0")}}, ev.causal_id);
        } else if (kind.rfind("audio.", 0) == 0) {
            bus_.publish("selector", "action.command",
                         {{"action", "listen_to"}, {"azimuth", payload_or(ev, "azimuth", "0")}}, ev.causal_id);
        } else {
            bus_.publish("selector", "action.command", {{"action", "attend"}}, ev.causal_id);
        }
        return true;
    }
   private:
    static std::string payload_or(const Event& ev, const std::string& key, const std::string& fallback) {
        auto it = ev.payload.find(key);
        return it == ev.payload.end() ? fallback : it->second;
    }
    void consider(const Event& ev) {
        if (!best_ || ev.tick > best_->tick ||
            (ev.tick == best_->tick && saliency(ev) > saliency(*best_))) {
            best_ = ev;
        }
    }
    static double saliency(const Event& ev) {
        auto it = ev.payload.find("saliency");
        if (it == ev.payload.end()) return 0.0;
        try { return std::stod(it->second); } catch (...) { return 0.0; }
    }
    EventBus& bus_;
    std::optional<Event> best_;
};

}  // namespace abrain
