#include <print>
#include <vector>

#include "core/binding.hpp"
#include "core/event_bus.hpp"
#include "core/memory_store.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    Binding binding(bus, store, 2);
    std::vector<Event> created;
    bus.subscribe("binding.created", [&](const Event& ev) { created.push_back(ev); });
    bus.publish("retina", "visual.onset", {{"saliency", "0.8"}}, "stim-1");
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.9"}}, "stim-1");
    if (created.size() != 1 || binding.bound_count() != 1) {
        std::println(stderr, "FAIL: same causal_id must bind"); return 1;
    }
    bus.clock().advance(10);
    bus.publish("retina", "visual.onset", {{"saliency", "0.8"}}, "stim-2");
    bus.clock().advance(10);
    bus.publish("cochlea", "audio.onset", {{"saliency", "0.9"}}, "stim-3");
    if (binding.bound_count() != 1) {
        std::println(stderr, "FAIL: distant events must not bind"); return 1;
    }
    if (store.size(MemoryKind::Episodic) != 1) {
        std::println(stderr, "FAIL: binding must store episodic entry"); return 1;
    }
    std::println("test_binding OK");
    return 0;
}
