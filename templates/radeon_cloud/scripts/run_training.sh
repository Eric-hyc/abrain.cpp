#!/usr/bin/env bash
# CPU tiny training only. GPU runs are done manually in the notebook.
set -euo pipefail
cd "$(dirname "$0")/.."
python3 -m json.tool abrain_training.ipynb > /dev/null
python3 scripts/train.py
python3 scripts/collect_report.py --cpu
echo "CPU tiny training OK"
