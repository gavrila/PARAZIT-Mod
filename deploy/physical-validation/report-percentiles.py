#!/usr/bin/env python3
"""Compute frame-time p95/p99 and AI request latency from staging evidence.

Usage: report-percentiles.py <benchmark_out_dir> <parazit-perf.jsonl> <server console log>
Writes percentiles.json in the benchmark output directory. Missing inputs are
reported explicitly, never treated as PASS.
"""
import json
import pathlib
import re
import statistics
import sys

def percentile(values, p):
    if not values: return None
    s = sorted(values)
    k = (len(s) - 1) * (p / 100.0)
    a, b = int(k), min(int(k) + 1, len(s) - 1)
    return round(s[a] + (s[b] - s[a]) * (k - a), 3)

out = pathlib.Path(sys.argv[1]); perf = pathlib.Path(sys.argv[2]); log = pathlib.Path(sys.argv[3])
frames = []
if perf.exists():
    for line in perf.read_text(encoding="utf-8", errors="replace").splitlines():
        try: row = json.loads(line)
        except json.JSONDecodeError: continue
        for key in ("frame_ms", "frameTimeMs", "frame_time_ms", "frame_ms_p95"):
            if isinstance(row.get(key), (int, float)): frames.append(float(row[key])); break
latencies = []
if log.exists():
    pending = {}
    for line in log.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"\s*(\d+)\s+\[PARAZIT-AI\] ANSWER SLOT=(\d+) TEXT=\"(.*)\"", line)
        if m and "Thinking locally" not in line and "Checking verified class help" not in line:
            latencies.append({"at_ms": int(m.group(1)), "slot": int(m.group(2)), "text": m.group(3)[:80]})
result = {
    "frame_samples": len(frames),
    "frame_ms_p95": percentile(frames, 95), "frame_ms_p99": percentile(frames, 99),
    "answer_count": len(latencies),
    "note": "AI request latency requires client send timestamps; answer timestamps are recorded from server console."
}
(out / "percentiles.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
print(json.dumps(result, indent=2))
