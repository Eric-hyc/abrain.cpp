#include <print>
#include <vector>

#include "core/event_bus.hpp"
#include "core/memory_store.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    std::vector<Event> audits;
    bus.subscribe("memory.write", [&](const Event& ev) { audits.push_back(ev); });
    store.write("apple", MemoryKind::Episodic, {{"color", "red"}}, 1);
    store.write("apple", MemoryKind::Semantic, {{"color", "red"}, {"fruit", "yes"}}, 2);
    if (!store.read(MemoryKind::Episodic, "apple").has_value() ||
        !store.read(MemoryKind::Semantic, "apple").has_value() ||
        store.read(MemoryKind::Procedural, "apple").has_value()) {
        std::println(stderr, "FAIL: kinds must be isolated"); return 1;
    }
    auto hits = store.query(MemoryKind::Semantic, {{"fruit", "yes"}});
    if (hits.size() != 1 || hits[0].key != "apple") {
        std::println(stderr, "FAIL: semantic query"); return 1;
    }
    if (!store.query(MemoryKind::Episodic, {{"fruit", "yes"}}).empty()) {
        std::println(stderr, "FAIL: episodic must not see semantic fields"); return 1;
    }
    if (audits.size() != 2) { std::println(stderr, "FAIL: write audit events"); return 1; }
    std::println("test_memory_store OK");
    return 0;
}
