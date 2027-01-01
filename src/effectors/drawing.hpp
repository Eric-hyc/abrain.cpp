#pragma once
// Drawing effector (M3). C++23, stdlib only.
// Executes a stroke sequence onto a virtual canvas and self-monitors:
// after drawing, it looks at its own canvas and corrects strokes whose
// rendered position differs from the target by more than the tolerance.
#include <cmath>
#include <string>
#include <vector>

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
    explicit Drawing(abrain::EventBus& bus) : bus_(bus) {}
    Stroke draw(const Stroke& stroke) {
        Stroke rendered{stroke.x + 1, stroke.y, stroke.intensity};  // fixed hand error +1 x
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
        draw({target.x - 1, target.y, target.intensity});
        bus_.publish("drawing", "stroke.corrected", {}, "draw");
        return true;
    }
    [[nodiscard]] const std::vector<Stroke>& canvas() const { return canvas_; }
   private:
    abrain::EventBus& bus_;
    std::vector<Stroke> canvas_;
};

}  // namespace abrain::effectors
