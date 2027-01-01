#pragma once
// Thalamus-like gate (M1/M3). C++23, standard library only.
// Three mechanisms (research notes: thalamic gating):
//  1) saliency threshold + per-tick quota (first cut),
//  2) reticular-nucleus competition: after a channel forwards, other
//     channels are hard-vetoed for `veto_ticks` (refractory / burst veto),
//  3) top-down bias: set_bias(channel, factor) from goals/working memory.
#include <cstdint>
#include <map>
#include <string>

#include "core/event_bus.hpp"

namespace abrain {

struct ThalamusConfig {
    double saliency_threshold = 0.3;
    std::uint64_t max_per_tick = 2;
    std::int64_t veto_ticks = 0;  // 0 = no veto (M1 behaviour)
};

class ThalamusGate {
   public:
    explicit ThalamusGate(EventBus& bus, ThalamusConfig cfg = {})
        : bus_(bus), cfg_(cfg) {
        bus_.subscribe("visual.", [this](const Event& ev) { decide(ev); });
        bus_.subscribe("audio.", [this](const Event& ev) { decide(ev); });
    }
    void set_bias(const std::string& channel, double factor) { biases_[channel] = factor; }
    [[nodiscard]] std::uint64_t forwarded() const { return forwarded_; }
    [[nodiscard]] std::uint64_t dropped() const { return dropped_; }
    [[nodiscard]] std::uint64_t vetoed() const { return vetoed_; }
   private:
    static std::string channel_of(const Event& ev) {
        return ev.kind.rfind("visual.", 0) == 0 ? "visual." : "audio.";
    }
    void decide(const Event& ev) {
        if (ev.tick != last_tick_) { last_tick_ = ev.tick; forwarded_this_tick_ = 0; }
        const std::string channel = channel_of(ev);
        if (cfg_.veto_ticks > 0 && veto_until_ >= ev.tick && channel != veto_channel_) {
            ++vetoed_;
            bus_.publish("thalamus", "gated.veto",
                         {{"origin_kind", ev.kind}, {"veto_channel", veto_channel_}},
                         ev.causal_id);
            return;
        }
        double saliency = 0.0;
        auto it = ev.payload.find("saliency");
        if (it != ev.payload.end()) {
            try { saliency = std::stod(it->second); } catch (...) { saliency = 0.0; }
        }
        auto bit = biases_.find(channel);
        const double effective = saliency * (bit == biases_.end() ? 1.0 : bit->second);
        if (effective >= cfg_.saliency_threshold && forwarded_this_tick_ < cfg_.max_per_tick) {
            ++forwarded_this_tick_;
            ++forwarded_;
            veto_channel_ = channel;
            veto_until_ = ev.tick + cfg_.veto_ticks;
            auto payload = ev.payload;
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
    std::map<std::string, double> biases_;
    std::int64_t last_tick_ = -1;
    std::int64_t veto_until_ = -1;
    std::string veto_channel_;
    std::uint64_t forwarded_this_tick_ = 0;
    std::uint64_t forwarded_ = 0;
    std::uint64_t dropped_ = 0;
    std::uint64_t vetoed_ = 0;
};

}  // namespace abrain
