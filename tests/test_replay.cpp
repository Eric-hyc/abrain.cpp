#include <print>

#include "core/event_bus.hpp"
#include "core/memory_store.hpp"
#include "core/replay.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    store.write("apple", MemoryKind::Episodic, {{"color", "red"}}, 1);
    store.write("apple", MemoryKind::Semantic, {{"color", "green"}}, 1);
    store.write("banana", MemoryKind::Episodic, {{"color", "yellow"}}, 2);
    store.write("once", MemoryKind::Episodic, {{"x", "1"}}, 3);
    ReplayConsolidator replay(store, 2);
    auto report = replay.replay({"apple", "apple", "banana", "banana", "once"});
    if (report.replayed != 5 || report.consolidated != 1 || report.kept_existing != 1) {
        std::println(stderr, "FAIL: replay counts ({} {} {})", report.replayed,
                     report.consolidated, report.kept_existing);
        return 1;
    }
    if (store.read(MemoryKind::Semantic, "banana")->value.at("color") != "yellow") {
        std::println(stderr, "FAIL: banana must consolidate"); return 1;
    }
    if (store.read(MemoryKind::Semantic, "apple")->value.at("color") != "green") {
        std::println(stderr, "FAIL: existing semantic must not be overwritten"); return 1;
    }
    if (store.read(MemoryKind::Semantic, "once").has_value()) {
        std::println(stderr, "FAIL: single occurrence must not consolidate"); return 1;
    }
    std::println("test_replay OK");
    return 0;
}
