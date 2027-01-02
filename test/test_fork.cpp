#include <print>

#include "core/event_bus.hpp"
#include "core/fork.hpp"
#include "core/memory_store.hpp"

using namespace abrain;

int main() {
    EventBus bus;
    MemoryStore store(bus);
    Neuromodulator mod;
    store.write("apple", MemoryKind::Semantic, {{"color", "red"}}, 1);
    auto snap = capture_snapshot(store, mod);
    store.write("junk", MemoryKind::Semantic, {{"x", "1"}}, 2);
    store.write("apple", MemoryKind::Semantic, {{"color", "blue"}}, 3);
    restore_snapshot(store, snap);
    if (store.read(MemoryKind::Semantic, "junk").has_value() ||
        store.read(MemoryKind::Semantic, "apple")->value.at("color") != "red") {
        std::println(stderr, "FAIL: restore must roll back fork practise"); return 1;
    }
    std::println("test_fork OK");
    return 0;
}
