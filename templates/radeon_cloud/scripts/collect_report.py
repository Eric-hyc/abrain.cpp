#!/usr/bin/env python3
"""Collect a training report without any GPU or LLM calls.

Reads reports/training_report.json if present; otherwise writes a
CPU-tiny placeholder report with the full v1.0 field set.
"""
import argparse
import json
import platform
import sys
from pathlib import Path


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cpu", action="store_true")
    args = ap.parse_args()
    root = Path(__file__).resolve().parents[1]
    existing = root / "reports" / "training_report.json"
    if existing.exists():
        print(f"found existing report: {existing}")
        return 0
    report = {
        "template": "abrain.cpp-training",
        "version": "1.0",
        "mode": "cpu" if args.cpu else "unknown",
        "platform": platform.platform(),
        "python": sys.version.split()[0],
        "config": {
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
        },
        "curve": [],
        "spikes": 0,
        "synapse_evals": 0,
        "sparsity": 0.0,
        "elapsed_s": 0.0,
        "gpu_hours": 0.0,
        "noncommercial": True,
        "runtime_llm_calls": 0,
        "touch": False,
    }
    out = root / "reports" / "training_report.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=2))
    print(f"wrote {out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
