# M1–M8 comprehensive evaluation (final seal gate)

> Not a re-run of unit tests. Only after every stage seal passes.
> Layout: framework/、extension/、test/、docs/. M8.5 paused;
> roundtable (E1) lives in extension/ and does not block M1–M8.

## Scope (10 items)
1. End-to-end loop: audio-visual events -> thalamic gate -> working
   memory/memory -> prediction/modulation -> action selection ->
   speech/drawing -> environment feedback -> self-attribution ->
   autobiography -> probe report.
2. Neuron backend swap: same task on LIF and dendritic neurons;
   record spikes, event sparsity, latency, completion rate, memory.
3. Long sequences and training: 32K/64K/128K smoke; small-scale
   training converges from random init; checkpoint/resume; GPU <= 2h.
4. Memory and curriculum: 5+ dialogue turns; new knowledge survives
   replay; forgetting controllable; autobiography narration;
   reproducible curriculum scheduling.
5. Action and creation: draw by instruction and explain; strokes
   observable step by step; self-correction from self-drawn results;
   short dialogue context consistent; no LLM calls at runtime.
6. Modulation and continual learning: three modulation channels change
   weights/actions; new tasks adapt online; forgetting controllable;
   fork practice merge / counterfactual rollback demonstrable.
7. Self and safety: decisions traceable; self-action prediction error
   below external-event error; report "what I did"; confidence
   correlates with accuracy; four safety switches pass smoke.
8. Boundaries and multi-environment: single instance stably separates
   self-caused from external events; boundary perturbation detected
   and recalibrated; self-state migrates across studio/room/desktop.
9. Non-target scan: no touch, no taste/smell, no LLM at runtime, no
   phenomenal-consciousness claims.
10. CI and reproducibility: GitHub Actions run lint, contract, unit,
    integration and CPU comprehensive smoke, all green; same config
    reproduces; evidence in PROGRESS.md.

## Metrics
Loop latency, task completion rate; event sparsity, spikes per task,
synapse evaluations; long-sequence latency/memory; training
convergence, resume success rate, GPU hours; memory retention,
forgetting rate, curriculum reproducibility; modulation effects on
weights/actions; self-attribution accuracy, calibration error;
safety-switch pass rate; non-target violations zero; regression
matrix pass rate 100%.

## Process
1. Freeze M1–M8 interfaces and configuration first (never test while editing).
2. Run the M1–M8 regression matrix.
3. Run the single-instance end-to-end loop.
4. Run LIF vs dendritic backend comparison.
5. Run long-sequence and training smoke.
6. Run memory/curriculum/modulation/self/safety/boundary suites.
7. Run the non-target scan.
8. Generate the comprehensive report into docs/PROGRESS.md.
9. Seal with commit SHA + CI run number (no tags); on failure, fix the
   responsible stage — never proceed to M9 with a failing seal.

## Report template
```json
{
  "evaluation": "M1-M8 comprehensive",
  "date": "YYYY-MM-DD",
  "commit": "<sha>",
  "ci_run": "<run number>",
  "regression_matrix_pass_rate": 0.0,
  "loop_latency_ticks": 0,
  "task_completion_rate": 0.0,
  "event_sparsity": 0.0,
  "spikes_per_task": 0,
  "synapse_evals_per_task": 0,
  "long_sequence": {"32k": {}, "64k": {}, "128k": {}},
  "training": {"converged": false, "resume_ok": false, "gpu_hours": 0.0},
  "memory_retention": 0.0,
  "forgetting_rate": 0.0,
  "self_attribution_accuracy": 0.0,
  "calibration_error": 0.0,
  "safety_switches_passed": 0,
  "non_target_violations": 0,
  "verdict": "pass | fail"
}
```
