#pragma once
// Metacognition + confidence calibration (M5.3). C++23, stdlib only.
// Records (confidence, correct?) pairs and measures calibration error:
// mean |confidence - correct|. A confident mistake is flagged and
// suggests rollback; unsure correctness suggests replay.
#include <cmath>
#include <cstddef>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain {

enum class MetaAdvice { Proceed, Uncertain, Rollback, Replay };

struct MetaRecord {
    double confidence = 0.0;
    bool correct = false;
};

class Metacognition {
   public:
    explicit Metacognition(EventBus& bus) : bus_(bus) {}
    MetaAdvice score(double confidence, bool correct) {
        records_.push_back({confidence, correct});
        MetaAdvice advice = MetaAdvice::Proceed;
        if (!correct && confidence >= 0.7) {
            advice = MetaAdvice::Rollback;
            bus_.publish("meta", "meta.wrong_confident",
                         {{"confidence", std::to_string(confidence)}}, "meta");
        } else if (!correct) {
            advice = MetaAdvice::Uncertain;
            bus_.publish("meta", "meta.uncertain",
                         {{"confidence", std::to_string(confidence)}}, "meta");
        } else if (confidence < 0.5) {
            advice = MetaAdvice::Replay;
        }
        last_ = advice;
        return advice;
    }
    [[nodiscard]] double calibration_error() const {
        if (records_.empty()) return 0.0;
        double sum = 0.0;
        for (const auto& r : records_) sum += std::abs(r.confidence - (r.correct ? 1.0 : 0.0));
        return sum / static_cast<double>(records_.size());
    }
    [[nodiscard]] double accuracy() const {
        if (records_.empty()) return 0.0;
        std::size_t ok = 0;
        for (const auto& r : records_) if (r.correct) ++ok;
        return static_cast<double>(ok) / static_cast<double>(records_.size());
    }
    [[nodiscard]] MetaAdvice last_advice() const { return last_; }
    [[nodiscard]] std::size_t count() const { return records_.size(); }
   private:
    EventBus& bus_;
    std::vector<MetaRecord> records_;
    MetaAdvice last_ = MetaAdvice::Proceed;
};

}  // namespace abrain
