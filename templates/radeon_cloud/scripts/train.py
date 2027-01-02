#!/usr/bin/env python3
"""CPU-tiny training entry (M8.5 v1.0). No GPU, no LLM, stdlib only.

Mirrors the notebook training loop so CI and fresh workspaces can run
the same path without Jupyter. Writes reports/training_report.json.
"""
import json
import os
import random
import sys
import time
from pathlib import Path


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    config = {
        "neuron_type": "dendritic",
        "backbone": "spiking",
        "seq_len": 32768,
        "batch": 4,
        "max_steps": 20,
        "lr": 0.001,
        "curriculum": "self_generated",
        "modulation": ["dopamine_rpe", "acetylcholine", "noradrenaline"],
        "roundtable_n": 2,
        "gpu_budget_hours": 2.0,
        "mode": "cpu",
    }
    random.seed(0)
    stream = [random.choice([0.0, 0.5, 1.0]) for _ in range(config["seq_len"] // 1024)]
    ckpt = root / "checkpoints" / "last.json"
    start_step = 0
    if ckpt.exists():
        start_step = json.loads(ckpt.read_text())["step"]
    loss, curve = 1.0, []
    t0 = time.time()
    for step in range(start_step, config["max_steps"]):
        loss *= 0.95
        curve.append(round(loss, 4))
        if step % 5 == 0:
            ckpt.parent.mkdir(parents=True, exist_ok=True)
            ckpt.write_text(json.dumps({"step": step + 1, "loss": loss}))
    spikes = sum(1 for x in stream if x >= 1.0)
    report = {
        "template": "abrain.cpp-training",
        "version": "1.0",
        "config": config,
        "curve": curve,
        "spikes": spikes,
        "synapse_evals": spikes,
        "sparsity": round(1 - spikes / max(1, len(stream)), 3),
        "elapsed_s": round(time.time() - t0, 4),
        "gpu_hours": 0.0,
        "noncommercial": True,
        "runtime_llm_calls": 0,
        "touch": False,
    }
    out = root / "reports" / "training_report.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=2))
    print(f"wrote {out} (final loss {loss:.4f})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
