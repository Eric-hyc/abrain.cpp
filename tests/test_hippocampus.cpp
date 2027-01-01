#include <print>

#include "core/event_bus.hpp"
#include "core/hippocampus.hpp"
#include "core/memory_store.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    store.write("apple", MemoryKind::Episodic, {{"color", "red"}}, 1);
    store.write("apple", MemoryKind::Semantic, {{"color", "green"}}, 1);
    store.write("banana", MemoryKind::Episodic, {{"color", "yellow"}}, 2);
    Hippocampus hippo(bus, store, 2);
    auto awake = hippo.sleep_replay({"banana", "banana"});
    if (awake.replayed != 0 || store.read(MemoryKind::Semantic, "banana").has_value()) {
        std::println(stderr, "FAIL: replay must not happen while awake"); return 1;
    }
    hippo.sleep();
    auto report = hippo.sleep_replay({"apple", "banana", "banana"});
    if (report.replayed != 6 || report.consolidated != 1 || report.kept_existing != 1) {
        std::println(stderr, "FAIL: sleep replay counts ({} {} {})", report.replayed,
                     report.consolidated, report.kept_existing);
        return 1;
    }
    if (store.read(MemoryKind::Semantic, "banana")->value.at("color") != "yellow") {
        std::println(stderr, "FAIL: banana must consolidate in sleep"); return 1;
    }
    if (store.read(MemoryKind::Semantic, "apple")->value.at("color") != "green") {
        std::println(stderr, "FAIL: existing semantic must not be overwritten"); return 1;
    }
    hippo.wake();
    std::println("test_hippocampus OK");
    return 0;
}
