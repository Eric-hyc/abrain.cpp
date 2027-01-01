# abrain.cpp training — Radeon Cloud training Notebook template

Public, non-commercial community template. Not a released agent,
not a product. It is a one-click training workspace for the M8
bionic backbone, for community reuse and compute-credit applications.

## Quick start

1. Open `abrain_training.ipynb` in a new Radeon Cloud workspace.
2. Run all cells. CPU tiny training finishes in <= 10 minutes.
3. For GPU: set `mode='gpu'` in cell 3. Single run <= 1-2h.
4. It writes `reports/training_report.json` (and GPU hours).

## Training workspace features

- Environment check (ROCm / PyTorch / AMD GPU + memory, CPU fallback)
- Unified, versioned training configuration (see `template.yaml`)
- LIF / multi-compartment dendritic neuron switch; spiking vs
  transformer-baseline backbone switch
- Data pipeline: roundtable interaction streams, self-generated
  curriculum, audio-visual alignment data; offline teacher only
  cleans/courses/evaluates, never runs at runtime
- Training loop with checkpoint / resume, training logs, GPU hours
- Monitoring: loss, sparsity, spike count, synapse evals, latency
- Evaluation report: config, data volume, GPU hours, convergence
  curve, long-sequence efficiency, baseline comparison, roundtable
  task metrics

## Constraints

- No CUDA-only operators; CPU can run the tiny training.
- Runtime calls no LLM. No touch / taste / smell.
- GPU budget: single run <= 1-2h, M8.5 total <= 5h.
- CI only validates notebook JSON + runs the CPU tiny training.
- Smoke checks are optional pre-flight only, not the template body.
