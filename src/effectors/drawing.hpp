#pragma once
// Drawing effector (M3, re-audited). C++23, stdlib only.
// The hand has a systematic +1 x error. Instead of hard-coding a
// compensation, the effector owns a cerebellar forward model: it
// predicts the offset, compensates by the prediction, observes the
// actual offset, and learns. Self-monitoring redraws only on a miss.
#include <cmath>
#include <string>
#include <vector>

#include "core/cerebellum.hpp"
#include "core/event_bus.hpp"

namespace abrain::effectors {

struct Stroke {
    int x = 0;
    int y = 0;
    double intensity = 1.0;
};

struct StrokeTarget {
    int x = 0;
    int y = 0;
    double intensity = 1.0;
};

class Drawing {
   public:
    explicit Drawing(abrain::EventBus& bus)
        : bus_(bus), model_(bus, {.learn_rate = 0.9, .error_threshold = 0.1}) {}
    Stroke draw(const Stroke& stroke) {
        const double predicted_offset = model_.predict(1.0, 0.0);
        const int cmd_x = stroke.x - static_cast<int>(std::lround(predicted_offset));
        Stroke rendered{cmd_x + 1, stroke.y, stroke.intensity};  // hand error
        model_.observe(1.0, 0.0, static_cast<double>(rendered.x - cmd_x), "draw");
        canvas_.push_back(rendered);
        bus_.publish("drawing", "stroke.done",
                     {{"x", std::to_string(rendered.x)}, {"y", std::to_string(rendered.y)}},
                     "draw");
        return rendered;
    }
    bool self_correct(const StrokeTarget& target, int tolerance = 0) {
        if (canvas_.empty()) return false;
        const Stroke& last = canvas_.back();
        if (std::abs(last.x - target.x) <= tolerance &&
            std::abs(last.y - target.y) <= tolerance) {
            return false;
        }
        draw({target.x, target.y, target.intensity});
        bus_.publish("drawing", "stroke.corrected", {}, "draw");
        return true;
    }
    [[nodiscard]] const std::vector<Stroke>& canvas() const { return canvas_; }
   private:
    abrain::EventBus& bus_;
    abrain::ForwardModel model_;
    std::vector<Stroke> canvas_;
};

}  // namespace abrain::effectors
