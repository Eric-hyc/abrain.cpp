#pragma once
// Continual learning (M4). C++23, standard library only.
// Online: pre/post pairings set eligibility traces; only when the
// plasticity window is open (acetylcholine) AND dopamine RPE arrives
// does a synapse consolidate. Offline: hippocampal sleep consolidates
// repeated episodes into semantic memory without overwriting it.
// Forks: practise on a snapshot; roll back if the result is worse.
#include <cstdint>
#include <string>
#include <vector>

#include "core/event_bus.hpp"
#include "core/fork.hpp"
#include "core/hippocampus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/plasticity.hpp"

namespace abrain {

class ContinualLearner {
   public:
    ContinualLearner(EventBus& bus, MemoryStore& store, Neuromodulator& mod,
                     ThreeFactorSynapse& syn, Hippocampus& hippo)
        : bus_(bus), store_(store), mod_(mod), syn_(syn), hippo_(hippo) {}
    void experience(const std::string& key, std::int64_t t_pre, std::int64_t t_post,
                    double rpe, double novelty = 0.5) {
        mod_.on_novelty(novelty);
        syn_.observe_pairing(key, t_pre, t_post);
        if (!mod_.plasticity_open()) return;
        mod_.on_reward_prediction_error(rpe);
        syn_.apply_modulation(key, mod_.modulatory_signal());
        bus_.publish("learner", "learned", {{"key", key}}, "learn");
    }
    [[nodiscard]] double weight(const std::string& key) const { return syn_.weight(key); }
    SleepReport sleep(const std::vector<std::string>& episodic_keys) {
        hippo_.sleep();
        auto report = hippo_.sleep_replay(episodic_keys);
        hippo_.wake();
        return report;
    }
    template <typename Trial, typename Accept>
    bool fork_practise(Trial&& trial, Accept&& acceptable) {
        auto snap = capture_snapshot(store_, mod_);
        trial(*this);
        if (acceptable(*this)) return true;
        restore_snapshot(store_, snap);
        return false;
    }
   private:
    EventBus& bus_;
    MemoryStore& store_;
    Neuromodulator& mod_;
    ThreeFactorSynapse& syn_;
    Hippocampus& hippo_;
};

}  // namespace abrain
