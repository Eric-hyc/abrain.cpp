# abrain.cpp — Progress timeline

Single source of truth in the repo. Session logs stay in the local
sandbox only (not committed). All entries are English.

| Milestone | Scope | CI evidence |
|---|---|---|
| M0 | Event/pulse protocol, event bus, CI | #5 success |
| M1 | Retina, cochlea, thalamic gate, working memory, action selection, closed loop | #14 success |
| M2 | Memory (episodic/semantic/procedural), binding, replay, input interfaces | #15 success |
| M3 | Basal ganglia, drawing/speech effectors, shared planner, dialogue | #23 success |
| M4 | Neuromod-gated continual learning, sleep, forks | #24 success |
| M5 | Probes, safety switches, self-model, metacognition | #26 success |
| M6 | Autobiography, curriculum, goal monitoring | #32 success |
| M7 | Roundtable (extension), other-model, env adapters, protocol freeze v1 | #34 success |
| M8 | Dendritic neurons, linear backbone, training stack, self-supervised objectives | #38 success |
| M8.5 | Radeon Cloud training template (paused, public, non-commercial) | #43 success |
| M9 | abrain-sim v1: detailed ion-channel neurons, glia/neurovascular, training-ready package | #55 success |
| M10 | External training protocol + BPU neuromorphic hardware abstraction | #57 success |
| M11 | Self-model / safety research (not published) | in progress |

## Current state

- Layout: `framework/` (runtime), `extension/` (roundtable),
  `test/`, `docs/`, `sim/` (M9+ reference model).
- No neural networks, no LLM calls at runtime. Local rules only:
  prediction error, three-factor plasticity, forward models.
- No tags are used. Seals are recorded as commit SHA + CI run number.
- Throttling (agent-side, not part of the product): sleep 30 every
  2 tool calls, sleep 25 before answering.

## Next

- M11: reportable, perturbable, calibratable self-model; boundary
  perturbation detection and recalibration; safety-switch stress tests.
