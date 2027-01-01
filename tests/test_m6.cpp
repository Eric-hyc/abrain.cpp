#include <print>
#include <vector>

#include "core/autobiography.hpp"
#include "core/curriculum.hpp"
#include "core/goal_monitor.hpp"

using namespace abrain;

int main() {
    Autobiography diary;
    diary.record({"self", "draw cat", "studio", "success", 1, {}});
    diary.record({"other", "draw dog", "studio", "success", 2, {}});
    diary.record({"self", "say hello", "room", "success", 3, {}});
    auto narrative = diary.narrate_self();
    if (narrative.size() != 2 || narrative[0].find("draw cat") == std::string::npos ||
        narrative[1].find("say hello") == std::string::npos) {
        std::println(stderr, "FAIL: self narrative must list only self actions"); return 1;
    }
    if (diary.recall_by_actor("other").size() != 1 || diary.size() != 3) {
        std::println(stderr, "FAIL: append-only diary must keep all episodes"); return 1;
    }
    Curriculum curriculum;
    curriculum.add({"easy", 0.1, 0.1, false});
    curriculum.add({"hard", 0.9, 0.8, false});
    if (curriculum.next_task()->name != "hard") {
        std::println(stderr, "FAIL: curriculum must pick hardest unmastered"); return 1;
    }
    curriculum.mark_done("hard", 0.05, 0.1);
    if (curriculum.next_task()->name != "easy") {
        std::println(stderr, "FAIL: mastered tasks must be skipped"); return 1;
    }
    GoalMonitor monitor;
    monitor.set_goal("draw_cat", 4);
    monitor.report_step(true);
    monitor.report_step(true);
    monitor.report_step(false);  // 1/3 failures: adjust, not help yet
    if (monitor.advise() != GoalAdvice::AdjustStrategy) {
        std::println(stderr, "FAIL: 1/3 failure must advise adjust"); return 1;
    }
    monitor.report_step(true);
    monitor.report_step(true);
    if (monitor.advise() != GoalAdvice::NextGoal) {
        std::println(stderr, "FAIL: completed goal must advise next goal"); return 1;
    }
    std::println("test_m6 OK");
    return 0;
}
