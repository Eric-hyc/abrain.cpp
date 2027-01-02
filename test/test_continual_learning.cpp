#include <print>

#include "core/continual_learning.hpp"
#include "core/event_bus.hpp"
#include "core/hippocampus.hpp"
#include "core/memory_store.hpp"
#include "core/modulation.hpp"
#include "core/plasticity.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    Neuromodulator mod;
    ThreeFactorSynapse syn;
    Hippocampus hippo(bus, store, 2);
    ContinualLearner learner(bus, store, mod, syn, hippo);
    learner.experience("new_task", 1, 2, 1.0);
    if (learner.weight("new_task") <= 0.0) {
        std::println(stderr, "FAIL: new task must adapt in one pairing"); return 1;
    }
    learner.experience("no_reward", 3, 4, 0.0);
    if (learner.weight("no_reward") != 0.0) {
        std::println(stderr, "FAIL: zero RPE must not consolidate"); return 1;
    }
    store.write("old", MemoryKind::Episodic, {{"v", "1"}}, 1);
    store.write("old", MemoryKind::Semantic, {{"v", "1"}}, 1);
    auto report = learner.sleep({"old", "old"});
    if (report.kept_existing != 1 ||
        store.read(MemoryKind::Semantic, "old")->value.at("v") != "1") {
        std::println(stderr, "FAIL: old semantic must survive sleep"); return 1;
    }
    store.write("probe", MemoryKind::Semantic, {{"v", "keep"}}, 1);
    auto snap = capture_snapshot(store, mod);
    store.write("probe", MemoryKind::Semantic, {{"v", "junk"}}, 2);
    restore_snapshot(store, snap);
    if (store.read(MemoryKind::Semantic, "probe")->value.at("v") != "keep") {
        std::println(stderr, "FAIL: fork rollback must restore memory"); return 1;
    }
    std::println("test_continual_learning OK");
    return 0;
}
