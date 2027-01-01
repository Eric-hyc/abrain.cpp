# abrain.cpp - brain-like architecture (not mechanism assembly)

Principle: replicate the brain's structure and working style first.
Each module maps to a brain region/system and communicates only via
events (spikes / prediction errors). No LLM calls at runtime.

| Brain structure | Code | Working style |
|---|---|---|
| Retina | src/sensory/retina.hpp | Fovea high-res, periphery coarse; change-only on/off, adaptation |
| Cochlea | src/sensory/cochlea.hpp | Time-frequency energy, transients, binaural azimuth, adaptation |
| Thalamus | src/core/thalamus_gate.hpp | Gate: saliency threshold + per-tick quota |
| Predictive cortex | src/core/cortex.hpp | Higher predicts lower; only prediction error goes up; local learning from residuals |
| Working memory | src/core/working_memory.hpp | Capacity-limited FIFO |
| Hippocampus | src/core/hippocampus.hpp | Sleep-only replay (forward + reverse), recurrence consolidation, no overwrite |
| Memory systems | src/core/memory_store.hpp | Episodic / semantic / procedural, isolated, audited writes |
| Basal ganglia | src/core/action_selection.hpp | Competition: highest saliency wins, one action |
| Neuromodulation | src/core/modulation.hpp | Arousal / novelty / reward gate thresholds and learning rates only |
| Input interfaces | src/sensory/input_interfaces.hpp | VideoSource/AudioSource; raw frames feed retina/cochlea only, never a model |

## Sleep replay (not mechanical copying)

- Only during sleep (BrainState::Asleep); awake replay is a no-op.
- Order: forward then reverse (sharp-wave-ripple-like bursts).
- Consolidation by recurrence (>= min_repeats); existing semantic entries are never overwritten.
- Unreplayed traces decay (forgetting). Neuromodulation should later gate what gets replayed (M4).

## Predictive-coding main line

Sensory reports changes -> thalamus gates -> cortex predicts and reports only errors -> errors drive local learning. Below threshold, the whole chain stays silent.

## Honestly not yet implemented

Spiking networks, STDP three-factor rules, cerebellar forward models, speech/drawing effectors, continual learning with state forking: M3-M5.
