#pragma once
// Minimal event bus (M0), C++20, standard library only.
// See docs/event_protocol.md. No LLM calls; timestamps are integer sim ticks.
#include <cstdint>
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace abrain {

struct Clock {
    std::int64_t tick = 0;
    std::int64_t advance(std::int64_t n = 1) {
        if (n < 0) throw std::invalid_argument("tick must be monotonic");
        tick += n;
        return tick;
    }
};

struct Event {
    std::int64_t tick;
    std::string source;
    std::string kind;
    std::map<std::string, std::string> payload;
    std::string causal_id;
    std::uint64_t seq = 0;  // assigned by EventBus::publish
};

using Handler = std::function<void(const Event&)>;

class EventBus {
   public:
    explicit EventBus(Clock* clock = nullptr) : clock_(clock ? *clock : Clock()) {}
    void subscribe(const std::string& kind_prefix, Handler handler) {
        subs_.emplace_back(kind_prefix, std::move(handler));
    }
    Event publish(const std::string& source, const std::string& kind,
                  std::map<std::string, std::string> payload = {},
                  const std::string& causal_id = "root") {
        Event ev{clock_.tick, source, kind, std::move(payload), causal_id, ++seq_};
        history_.push_back(ev);
        for (const auto& [prefix, handler] : subs_) {
            if (kind.rfind(prefix, 0) == 0) handler(ev);  // prefix match
        }
        return ev;  // NRVO / copy elision; do NOT std::move here (-Wpessimizing-move)
    }
    Clock& clock() { return clock_; }
    const std::vector<Event>& history() const { return history_; }
   private:
    Clock clock_;
    std::uint64_t seq_ = 0;
    std::vector<std::pair<std::string, Handler>> subs_;
    std::vector<Event> history_;
};

}  // namespace abrain
