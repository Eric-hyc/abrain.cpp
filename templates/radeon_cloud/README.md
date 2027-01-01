# abrain.cpp training — Radeon Cloud Notebook template

Public, non-commercial community template. Not a released agent,
not a product. It packages the M8 bionic backbone + roundtable
training so anyone can reproduce it in a fresh Radeon Cloud workspace.

## Quick start

1. Open `abrain_training.ipynb` in a new Radeon Cloud workspace.
2. Run all cells. CPU tiny training finishes in <= 10 minutes.
3. For GPU: set `TRAINING_MODE = 'gpu'` in cell 3. Single run <= 1h.
4. It writes `reports/training_report.json` (and GPU hours).

## What it does

Environment check (ROCm / PyTorch / GPU, CPU fallback) -> LIF vs
dendritic neuron switch -> synthetic data -> small training smoke
(offline teacher is a placeholder, not executed) -> long-sequence
efficiency (32K default) -> 2-agent roundtable -> report.

## Constraints

- No CUDA-only operators; CPU can run the tiny training.
- Runtime calls no LLM. No touch / taste / smell.
- GPU budget: single run <= 1h, M8.5 total <= 5h.
- CI only validates notebook JSON + runs the CPU tiny training.
