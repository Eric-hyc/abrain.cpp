#pragma once
// Dialogue / instruction handling (M3). C++23, stdlib only.
// Parses a tiny command vocabulary and drives the shared ActionPlanner.
// Context: the last successful goal is remembered, so "again" repeats it
// and follow-ups stay consistent. Unknown commands do nothing.
#include <optional>
#include <string>

#include "core/action_planner.hpp"
#include "core/event_bus.hpp"

namespace abrain {

struct Goal {
    std::string kind;  // "draw_cat" or "say_hello"
    int x = 0;
    int y = 0;
};

class Dialogue {
   public:
    explicit Dialogue(ActionPlanner& planner) : planner_(planner) {}
    std::optional<Goal> handle(const std::string& text) {
        if (text == "again") {
            if (!last_) return std::nullopt;
            return execute(*last_);
        }
        if (text.rfind("draw cat at ", 0) == 0) {
            const std::string rest = text.substr(12);  // "draw cat at " is 12 chars
            const auto space = rest.find(' ');
            if (space == std::string::npos) return std::nullopt;
            try {
                Goal goal{"draw_cat", std::stoi(rest.substr(0, space)),
                          std::stoi(rest.substr(space + 1))};
                return execute(goal);
            } catch (...) {
                return std::nullopt;
            }
        }
        if (text == "say hello") return execute(Goal{"say_hello", 0, 0});
        return std::nullopt;
    }
    [[nodiscard]] const std::optional<Goal>& last_goal() const { return last_; }
   private:
    std::optional<Goal> execute(const Goal& goal) {
        bool ok = false;
        if (goal.kind == "draw_cat") ok = planner_.plan_draw_cat(goal.x, goal.y);
        else if (goal.kind == "say_hello") ok = planner_.plan_say_hello();
        if (ok) last_ = goal;
        return ok ? std::optional<Goal>(goal) : std::nullopt;
    }
    ActionPlanner& planner_;
    std::optional<Goal> last_;
};

}  // namespace abrain
