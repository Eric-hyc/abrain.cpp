#!/usr/bin/env python3
"""Collect a CPU training report without any GPU or LLM calls."""
import argparse
import json
import platform
import sys
from pathlib import Path

def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cpu", action="store_true")
    args = ap.parse_args()
    report = {
        "template": "abrain.cpp-training",
        "version": "0.1",
        "mode": "cpu" if args.cpu else "unknown",
        "platform": platform.platform(),
        "python": sys.version.split()[0],
        "neuron_type": "dendritic",
        "seq_len": 32768,
        "roundtable_n": 2,
        "spikes": 0,
        "synapse_evals": 0,
        "elapsed_s": 0.0,
        "gpu_hours": 0.0,
        "noncommercial": True,
        "runtime_llm_calls": 0,
        "touch": False,
    }
    out = Path(__file__).resolve().parents[1] / "reports" / "training_report.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=2))
    print(f"wrote {out}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
