#pragma once
// Thalamus-like gate (M1). C++23, standard library only.
// Sensory events (visual./audio.) enter; only salient, quota-allowed ones
// are forwarded as gated.forward, the rest are audited as gated.drop.
#include <cstdint>
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

struct ThalamusConfig {
    double saliency_threshold = 0.3;
    std::uint64_t max_per_tick = 2;
};

class ThalamusGate {
   public:
    explicit ThalamusGate(EventBus& bus, ThalamusConfig cfg = {})
        : bus_(bus), cfg_(cfg) {
        bus_.subscribe("visual.", [this](const Event& ev) { decide(ev); });
        bus_.subscribe("audio.", [this](const Event& ev) { decide(ev); });
    }
    [[nodiscard]] std::uint64_t forwarded() const { return forwarded_; }
    [[nodiscard]] std::uint64_t dropped() const { return dropped_; }
   private:
    void decide(const Event& ev) {
        if (ev.tick != last_tick_) { last_tick_ = ev.tick; forwarded_this_tick_ = 0; }
        double saliency = 0.0;
        auto it = ev.payload.find("saliency");
        if (it != ev.payload.end()) {
            try { saliency = std::stod(it->second); } catch (...) { saliency = 0.0; }
        }
        if (saliency >= cfg_.saliency_threshold && forwarded_this_tick_ < cfg_.max_per_tick) {
            ++forwarded_this_tick_;
            ++forwarded_;
            auto payload = ev.payload;  // forward full sensory payload (x/y, azimuth...)
            payload["origin_kind"] = ev.kind;
            bus_.publish("thalamus", "gated.forward", payload, ev.causal_id);
        } else {
            ++dropped_;
            bus_.publish("thalamus", "gated.drop",
                         {{"origin_kind", ev.kind}, {"saliency", std::to_string(saliency)}},
                         ev.causal_id);
        }
    }
    EventBus& bus_;
    ThalamusConfig cfg_;
    std::int64_t last_tick_ = -1;
    std::uint64_t forwarded_this_tick_ = 0;
    std::uint64_t forwarded_ = 0;
    std::uint64_t dropped_ = 0;
};

}  // namespace abrain
