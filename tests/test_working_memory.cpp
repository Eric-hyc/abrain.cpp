#include <print>

#include "core/event_bus.hpp"
#include "core/working_memory.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    WorkingMemory wm(bus, 3);
    wm.store("visual.onset", {{"saliency", "0.8"}}, 1);
    if (!wm.recall("visual.onset").has_value() ||
        wm.recall("visual.onset")->payload.at("saliency") != "0.8") {
        std::println(stderr, "FAIL: recall after store"); return 1;
    }
    if (wm.recall("missing").has_value()) {
        std::println(stderr, "FAIL: miss must be empty"); return 1;
    }
    wm.store("visual.onset", {{"saliency", "0.9"}}, 2);
    if (wm.size() != 1 || wm.recall("visual.onset")->payload.at("saliency") != "0.9") {
        std::println(stderr, "FAIL: update in place"); return 1;
    }
    wm.store("audio.onset", {}, 3);
    wm.store("visual.offset", {}, 4);
    wm.store("audio.offset", {}, 5);
    if (wm.size() != 3 || wm.recall("visual.onset").has_value()) {
        std::println(stderr, "FAIL: oldest must be evicted at capacity"); return 1;
    }
    bus.publish("thalamus", "gated.forward",
                {{"origin_kind", "visual.onset"}, {"saliency", "0.7"}}, "c1");
    if (!wm.recall("visual.onset").has_value()) {
        std::println(stderr, "FAIL: gated.forward must auto-store"); return 1;
    }
    wm.clear();
    if (wm.size() != 0) { std::println(stderr, "FAIL: clear must empty"); return 1; }
    std::println("test_working_memory OK");
    return 0;
}
