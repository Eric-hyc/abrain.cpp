#pragma once
// Speech effector (M3). C++23, stdlib only.
// Turns a semantic intent into a phoneme sequence and utters it as
// events (no audio synthesis yet; the cochlea hears its own output).
#include <string>
#include <vector>

#include "core/event_bus.hpp"

namespace abrain::effectors {

inline std::vector<std::string> phonemes_for(const std::string& intent) {
    if (intent == "hello") return {"h", "eh", "l", "ow"};
    if (intent == "draw") return {"d", "r", "aa"};
    if (intent == "cat") return {"k", "ae", "t"};
    return {intent};
}

class Speech {
   public:
    explicit Speech(abrain::EventBus& bus) : bus_(bus) {}
    std::vector<std::string> utter(const std::string& intent,
                                   const std::string& causal_id = "speak") {
        auto phonemes = phonemes_for(intent);
        for (const auto& ph : phonemes) {
            bus_.publish("speech", "phoneme", {{"phoneme", ph}, {"intent", intent}}, causal_id);
        }
        bus_.publish("speech", "utterance.done", {{"intent", intent}}, causal_id);
        return phonemes;
    }
   private:
    abrain::EventBus& bus_;
};

}  // namespace abrain::effectors
