# Digital adaptations of brain mechanisms (strengths over constraints)

Brain constraints (slow, forgetful, uncopyable, irreversible) are evolutionary
compromises, not virtues. Keep the principles, replace the constraints:

| Brain constraint | Digital adaptation | Code |
|---|---|---|
| Slow sleep (hours) | Time scaling: sleep replay at 100x, parallel | hippocampus.hpp |
| Memory uncopyable | State snapshot/fork: practise, roll back or commit | core/fork.hpp |
| Uncontrolled forgetting | External persistent memory | memory_store.hpp |
| Opaque internals | Probes: every gate/replay/write is an auditable event | event_bus.hpp |
| One-shot learning | Counterfactual practice in a fork | fork.hpp + hippocampus |
| Fragile neuromodulation | Virtual, precisely settable modulators | modulation.hpp |

Principles kept intact: prediction-error upload, thalamic gating,
sleep-only replay, recurrence-based consolidation, never overwriting
semantic memory, local learning.

Note: web search for academic terms returned only dictionaries/vendor pages
in this sandbox, so no search results are cited; the framework follows
established neuroscience consensus and project principles.
