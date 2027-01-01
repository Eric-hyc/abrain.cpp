#pragma once
// Cross-modal binding (M2). C++23, standard library only.
// A visual and an audio event bind when they share a causal_id, or when
// they arrive within `window` ticks. On a pair, binding.created is
// published and the pair is stored as an episodic entry.
#include <cstdint>
#include <optional>

#include "core/event_bus.hpp"
#include "core/memory_store.hpp"

namespace abrain {

class Binding {
   public:
    Binding(EventBus& bus, MemoryStore& store, std::int64_t window = 2)
        : bus_(bus), store_(store), window_(window) {
        bus_.subscribe("visual.", [this](const Event& ev) { observe(ev, true); });
        bus_.subscribe("audio.", [this](const Event& ev) { observe(ev, false); });
    }
    [[nodiscard]] std::size_t bound_count() const { return bound_; }
   private:
    void observe(const Event& ev, bool visual) {
        if (visual) {
            if (pending_audio_ && (ev.causal_id == pending_audio_->causal_id ||
                                   std::abs(ev.tick - pending_audio_->tick) <= window_)) {
                bind(ev, *pending_audio_);
            }
            pending_visual_ = ev;
        } else {
            if (pending_visual_ && (ev.causal_id == pending_visual_->causal_id ||
                                    std::abs(ev.tick - pending_visual_->tick) <= window_)) {
                bind(*pending_visual_, ev);
            }
            pending_audio_ = ev;
        }
    }
    void bind(const Event& v, const Event& a) {
        ++bound_;
        const std::string key = "bind:" + std::to_string(v.tick) + ":" + v.causal_id;
        store_.write(key, MemoryKind::Episodic,
                     {{"visual_kind", v.kind}, {"audio_kind", a.kind}, {"causal_id", v.causal_id}},
                     v.tick);
        bus_.publish("binding", "binding.created",
                     {{"visual_kind", v.kind}, {"audio_kind", a.kind}}, v.causal_id);
    }
    EventBus& bus_;
    MemoryStore& store_;
    std::int64_t window_;
    std::optional<Event> pending_visual_;
    std::optional<Event> pending_audio_;
    std::size_t bound_ = 0;
};

}  // namespace abrain
