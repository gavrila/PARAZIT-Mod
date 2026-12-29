#!/usr/bin/env python3
"""Compute staging frame-time p95/p99, CPU/RSS and AI answer counts.

Usage: report-percentiles.py <out_dir> <parazit-perf.jsonl> <server console log>
Writes percentiles.json. Missing inputs are reported explicitly, never PASS.
Frame samples are the per-interval maxima recorded by g_parazitPerfStats
(frameGapMaxMs/frameMaxMs); p95/p99 are upper-bound percentiles over those windows.
"""
import json
import pathlib
import re
import sys


def percentile(values, p):
    if not values:
        return None
    s = sorted(values)
    k = (len(s) - 1) * (p / 100.0)
    a, b = int(k), min(int(k) + 1, len(s) - 1)
    return round(s[a] + (s[b] - s[a]) * (k - a), 3)


def main():
    out = pathlib.Path(sys.argv[1]); perf = pathlib.Path(sys.argv[2]); log = pathlib.Path(sys.argv[3])
    gap_max, frame_max, cpu, rss, clients, uptime = [], [], [], [], [], []
    rows = []
    if perf.exists():
        for line in perf.read_text(encoding="utf-8", errors="replace").splitlines():
            try:
                row = json.loads(line)
            except json.JSONDecodeError:
                continue
            rows.append(row)
            if isinstance(row.get("frameGapMaxMs"), (int, float)): gap_max.append(float(row["frameGapMaxMs"]))
            if isinstance(row.get("frameMaxMs"), (int, float)): frame_max.append(float(row["frameMaxMs"]))
            if isinstance(row.get("cpuPercent"), (int, float)): cpu.append(float(row["cpuPercent"]))
            if isinstance(row.get("rssMb"), (int, float)): rss.append(float(row["rssMb"]))
            if isinstance(row.get("clients"), int) and row.get("frames", 0) > 1: clients.append(int(row["clients"]))
            if isinstance(row.get("processUptime"), (int, float)): uptime.append(float(row["processUptime"]))
    gameplay = [r for r in rows if isinstance(r.get("gameplayFrames"), (int, float)) and r.get("gameplayFrames", 0) > 0]
    p50 = [float(r["frameGameplayP50Ms"]) for r in gameplay if isinstance(r.get("frameGameplayP50Ms"), (int, float))]
    p95 = [float(r["frameGameplayP95Ms"]) for r in gameplay if isinstance(r.get("frameGameplayP95Ms"), (int, float))]
    p99 = [float(r["frameGameplayP99Ms"]) for r in gameplay if isinstance(r.get("frameGameplayP99Ms"), (int, float))]
    gmax = [float(r["frameGameplayMaxMs"]) for r in gameplay if isinstance(r.get("frameGameplayMaxMs"), (int, float))]
    answers = []
    if log.exists():
        for line in log.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"\s*(\d+)\s+\[PARAZIT-AI\] ANSWER SLOT=(\d+) TEXT=\"(.*)\"", line)
            if m and "Thinking locally" not in line and "Checking verified class help" not in line:
                answers.append({"at_ms": int(m.group(1)), "slot": int(m.group(2)), "text": m.group(3)[:100]})
    result = {
        "frame_windows": len(gap_max),
        "frame_gap_max_ms_p95": percentile(gap_max, 95),
        "frame_gap_max_ms_p99": percentile(gap_max, 99),
        "frame_gap_max_ms_max": round(max(gap_max), 3) if gap_max else None,
        "frame_max_ms_p95": percentile(frame_max, 95),
        "frame_max_ms_p99": percentile(frame_max, 99),
        "frame_gameplay_windows": len(gameplay),
        "frame_gameplay_p50_ms_max": round(max(p50), 3) if p50 else None,
        "frame_gameplay_p95_ms_max": round(max(p95), 3) if p95 else None,
        "frame_gameplay_p99_ms_max": round(max(p99), 3) if p99 else None,
        "frame_gameplay_max_ms_max": round(max(gmax), 3) if gmax else None,
        "frame_gameplay_last_by_map": {r.get("map", "?"): {k: r.get(k) for k in ("gameplayFrames", "frameGameplayP50Ms", "frameGameplayP95Ms", "frameGameplayP99Ms", "frameGameplayMaxMs", "clients")} for r in gameplay},
        "cpu_percent_avg": round(sum(cpu) / len(cpu), 2) if cpu else None,
        "cpu_percent_max": round(max(cpu), 2) if cpu else None,
        "rss_mb_max": round(max(rss), 2) if rss else None,
        "clients_max": max(clients) if clients else None,
        "process_uptime_max_s": max(uptime) if uptime else None,
        "ai_answer_count": len(answers),
        "ai_answers": answers[-20:],
        "note": "Frame p95/p99 are computed from g_parazitPerfStats per-window maxima; AI latency requires client send timestamps plus server answer timestamps.",
    }
    (out / "percentiles.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
