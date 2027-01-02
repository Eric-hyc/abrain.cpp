# Digital adaptations of brain mechanisms

Brain constraints (slow, forgetful, uncopyable, irreversible) are
evolutionary compromises, not virtues. Keep the principles, replace
the constraints:

| Brain constraint | Digital adaptation | Code |
|---|---|---|
| Slow sleep (hours) | Time scaling: sleep replay at 100x, parallel | `framework/core/hippocampus.hpp` |
| Memory uncopyable | State snapshot/fork: practise, roll back or commit | `framework/core/fork.hpp` |
| Uncontrolled forgetting | External persistent memory | `framework/core/memory_store.hpp` |
| Opaque internals | Probes: every gate/replay/write is an auditable event | `framework/core/event_bus.hpp` |
| One-shot learning | Counterfactual practice in a fork | `framework/core/fork.hpp` |
| Fragile neuromodulation | Virtual, precisely settable modulators | `framework/core/modulation.hpp` |

Principles kept intact: prediction-error upload, thalamic gating,
sleep-only replay, recurrence-based consolidation, never overwriting
semantic memory, local learning.
