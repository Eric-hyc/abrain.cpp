# abrain.cpp — brain-like architecture

Principle: replicate the brain's structure and working style first.
Each module maps to a brain region/system and communicates only via
events (spikes / prediction errors). No LLM calls at runtime.

| Brain structure | Code | Working style |
|---|---|---|
| Retina | `framework/sensory/retina.hpp` | Fovea high-resolution, periphery coarse; change-only on/off; adaptation gain |
| Cochlea | `framework/sensory/cochlea.hpp` | Time-frequency energy, transients, binaural azimuth; transient-only |
| Thalamus | `framework/core/thalamus_gate.hpp` | Gate: saliency threshold + per-tick quota + reticular veto + top-down bias |
| Predictive cortex | `framework/core/cortex.hpp` | Higher predicts lower; only prediction error goes up; local learning |
| Working memory | `framework/core/working_memory.hpp` | Capacity-limited FIFO (default 4) |
| Hippocampus | `framework/core/hippocampus.hpp` | Sleep-only forward+reverse replay; recurrence consolidation; no overwrite |
| Memory systems | `framework/core/memory_store.hpp` | Episodic / semantic / procedural, isolated, audited writes |
| Basal ganglia | `framework/core/basal_ganglia.hpp` | Disinhibition: direct release / indirect suppression / hyperdirect brake |
| Neuromodulation | `framework/core/modulation.hpp` | Dopamine RPE, acetylcholine attention, noradrenaline arousal — gating only |
| Dendritic neuron | `framework/neurons/neuron.hpp` | Membrane potential, dendritic plateaus, refractory, adaptive threshold |
| Input interfaces | `framework/sensory/input_interfaces.hpp` | VideoSource/AudioSource; raw frames feed retina/cochlea only, never a model |

## Sleep replay (not mechanical copying)

- Only during sleep (`BrainState::Asleep`); awake replay is a no-op.
- Order: forward then reverse (sharp-wave-ripple-like bursts).
- Consolidation by recurrence; existing semantic entries are never
  overwritten. Neuromodulation should later gate what gets replayed.

## Predictive-coding main line

Sensory reports changes -> thalamus gates -> cortex predicts and
reports only errors -> errors drive local learning. Below threshold,
the whole chain stays silent.
