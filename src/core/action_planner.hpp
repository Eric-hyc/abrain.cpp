#pragma once
// Shared action planner (M3). C++23, stdlib only.
// One planner serves both effectors: a goal becomes either a stroke
// sequence (draw) or a phoneme sequence (speak), via the same
// basal-ganglia selection step. No separate speech/drawing models.
#include <string>
#include <vector>

#include "core/basal_ganglia.hpp"
#include "core/event_bus.hpp"
#include "effectors/drawing.hpp"
#include "effectors/speech.hpp"

namespace abrain {

class ActionPlanner {
   public:
    ActionPlanner(EventBus& bus, BasalGanglia& ganglia, effectors::Drawing& drawing,
                  effectors::Speech& speech)
        : bus_(bus), ganglia_(ganglia), drawing_(drawing), speech_(speech) {}
    bool plan_draw_cat(int x, int y, const std::string& causal_id = "plan") {
        auto winner = ganglia_.select({{"draw_stroke", 0.9}, {"speak", 0.4}});
        if (!winner || *winner != "draw_stroke") return false;
        drawing_.draw({x, y, 1.0});
        drawing_.self_correct({x, y});
        bus_.publish("planner", "plan.done", {{"goal", "draw_cat"}}, causal_id);
        return true;
    }
    bool plan_say_hello(const std::string& causal_id = "plan") {
        auto winner = ganglia_.select({{"speak", 0.9}, {"draw_stroke", 0.4}});
        if (!winner || *winner != "speak") return false;
        speech_.utter("hello", causal_id);
        bus_.publish("planner", "plan.done", {{"goal", "say_hello"}}, causal_id);
        return true;
    }
   private:
    EventBus& bus_;
    BasalGanglia& ganglia_;
    effectors::Drawing& drawing_;
    effectors::Speech& speech_;
};

}  // namespace abrain
