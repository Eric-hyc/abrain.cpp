# Event / pulse / timestamp protocol (minimal v0.1)

All modules communicate only through events, never by reading each
other's internal state. Runtime calls no LLM; this protocol has no
token/LLM interface.

## 1. Simulation clock
- Single clock: `Clock.tick`, a monotonically increasing integer
  (1 tick = 10 ms of simulated time, configurable).
- Business code must not use wall-clock time for logic; wall clock is
  only for logging/performance statistics.
- Every event carries `tick` (issue time). Receivers use `tick` for
  expiry and cross-modal synchronisation windows.

## 2. Event envelope
```cpp
// Implemented in framework/core/event_bus.hpp (C++23, stdlib only)
struct Event {
    std::int64_t tick;
    std::string source;                       // e.g. "retina" / "cochlea"
    std::string kind;                         // e.g. "visual.onset" / "action.done"
    std::map<std::string, std::string> payload;
    std::string causal_id;                    // one stimulus/action chain
    std::uint64_t seq = 0;                    // assigned by the bus
};
```
Rules: events are immutable (correct by publishing a new event);
subscription is by `kind` prefix; delivery follows `seq` order.

## 3. Pulses (neuron level, M8+)
- `Spike(tick, neuron_id)`: a neuron fires at a tick. The pulse layer
  still records through the event bus for probing.

## 4. Prediction error
- Higher areas predict lower areas; sensory layers upload only error,
  never raw frames/waveforms: `error.visual` / `error.audio`, with
  `predicted`, `observed`, `residual`, `tick`. Below threshold, no event.

## 5. Neuromodulation broadcast
- Global state `NeuromodState(dopamine, acetylcholine, noradrenaline)`
  updated once per tick; consumers read the snapshot, not events.
  Modulation only gates thresholds and learning rates.

## 6. Memory read/write (interface only at M0)
```cpp
class MemoryStore {
 public:
  virtual void write(const std::string& key, MemoryKind kind,
                     const std::map<std::string, std::string>& value,
                     std::int64_t tick) = 0;
  virtual std::optional<std::map<std::string, std::string>> read(
      MemoryKind kind, const std::string& key) = 0;
  virtual std::vector<std::map<std::string, std::string>> query(
      MemoryKind kind, const std::map<std::string, std::string>& predicate,
      std::size_t limit = 10) = 0;
};
```
Writes carry `tick` and `kind` (episodic/semantic/procedural); every
write also appends a `memory.write` audit event.

## 7. Action / efference
- Actions go out as `action.command` (action, parameters, `causal_id`);
  executors reply `action.done` with the same `causal_id`; environment
  feedback re-enters as sensory events (closed loop).

## 8. Naming
- Module names: lowercase with underscores. `kind`: `domain.subtype`,
  all lowercase. Sensory events always carry `saliency` (0..1) and
  `predicted`, for thalamic gating.
