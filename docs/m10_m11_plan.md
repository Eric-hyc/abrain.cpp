# M10 / M11 — pragmatic redesign (+ BPU)

## M10: external training + internal benchmarks (pragmatic)
- Tiers: CPU tiny / single GPU / multi-GPU / cluster / neuromorphic
  mock. Each tier: minimal config, data version, seed, commit,
  GPU-hour budget, expected checkpoint.
- Protocol: experiment card, one checkpoint format
  (`abrain-ckpt-v1`), `training_report.json`, `eval_report.json`,
  license + safety review.
- Internal benchmark board: same-scale Transformer / small multimodal
  baselines; report long-sequence latency, memory, event sparsity,
  synapse evaluations, continual adaptation, self-attribution.
- External checkpoints are re-imported and must pass M1-M9 regression
  before acceptance. No claim of full superiority; structural axes only.
- No release, no commercialization. Cooperation is for compute/hardware.

## M11: scale-up backends + self/safety research (not published)
- Backends: GPU cluster, FPGA, neuromorphic mock (BPU). The framework
  fills neurons per hardware tier; 86B is a theoretical ceiling only.
- Self-model: reportable, perturbable, calibratable (goal, attention
  focus, memory source, confidence, modulation, self/other/env).
- Safety: attention freeze, value reset, memory isolation, emergency
  stop; boundary perturbation detection and recalibration.
- No phenomenal consciousness / personality claims, no taste/smell,
  no touch, no arbitrary physical tasks, no whole-brain copy.

## BPU (Brain Processing Unit)
- Event-driven, sparse, low-power neuromorphic hardware abstraction.
- Backends: CPU / GPU / FPGA / neuromorphic mock, same spike stream,
  different cost models. Energy/latency are models, not measurements.
- Code: `sim/bpu.hpp`. First hardware target is the mock; real silicon
  is out of scope until the software protocol stabilizes.
