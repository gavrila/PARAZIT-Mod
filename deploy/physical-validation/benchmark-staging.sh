#!/usr/bin/env bash
# Sequential staging benchmark driver for /opt/parazit-staging-4.1.0.
# Only touches the isolated staging process; production 27960/service is never stopped.
set -euo pipefail
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
STAGE_USER="${STAGE_USER:-parazit-stage}"
PORT="${PORT:-27961}"
SAMPLE_SECONDS="${SAMPLE_SECONDS:-60}"
OUT="${OUT:-$STAGE_ROOT/logs/benchmark-$(date -u +%Y%m%dT%H%M%SZ)}"
LOG="$STAGE_ROOT/server/parazit/staging-4.1.0.log"
CONSOLE="$STAGE_ROOT/server/parazit/etconsole.log"
PERF="$STAGE_ROOT/server/parazit/parazit-perf.jsonl"
mkdir -p "$OUT"

die() { echo "ERROR: $*" >&2; exit 1; }
stage_pid() {
  # Run-staging execs ./etlded.x86_64 with cwd=$STAGE_ROOT/server; cmdline may
  # not contain the absolute path, so verify /proc/<pid>/cwd explicitly.
  local p pid cwd cmd
  for p in /proc/[0-9]*; do
    [ -r "$p/cmdline" ] || continue
    cwd="$(readlink -f "$p/cwd" 2>/dev/null || true)"
    [ "$cwd" = "$STAGE_ROOT/server" ] || continue
    cmd="$(tr '\0' ' ' < "$p/cmdline" 2>/dev/null || true)"
    case "$cmd" in *etlded*|*etded*) pid="${p#/proc/}"; echo "$pid"; return 0;; esac
  done
  return 1
}
run_stage() { if [ "$(id -u)" = "0" ]; then runuser -u "$STAGE_USER" -- "$STAGE_ROOT/run-staging.sh" "$1"; else "$STAGE_ROOT/run-staging.sh" "$1"; fi; }
stop_stage() {
  local pid; pid="$(stage_pid || true)"
  [ -n "$pid" ] || return 0
  # Safety: verify cwd is exactly the staging server directory before stopping.
  [ "$(readlink -f "/proc/$pid/cwd" 2>/dev/null || true)" = "$STAGE_ROOT/server" ] || die "PID $pid is not staging cwd; refusing to stop"
  kill "$pid" 2>/dev/null || true
  for _ in $(seq 1 30); do [ -d "/proc/$pid" ] || return 0; sleep 0.2; done
  die "Staging PID $pid did not stop cleanly"
}
verify_bound() {
  (ss -lunp 2>/dev/null || true) | grep -qE "127\.0\.0\.1[^ ]*:${PORT}\b" || die "Staging not bound to 127.0.0.1:$PORT"
  if (ss -lunp 2>/dev/null || true) | grep -E ":${PORT}\b" | grep -vq "127\.0\.0\.1[^ ]*:${PORT}\b"; then die "Staging port $PORT bound beyond loopback"; fi
}
start_synced() {
  local mode="$1" expected="$2"
  stop_stage
  rm -f "$CONSOLE" "$LOG" "$PERF"
  if [ "$(id -u)" = "0" ]; then
    runuser -u "$STAGE_USER" -- nohup "$STAGE_ROOT/run-staging.sh" "$mode" > "$OUT/launch-$mode.log" 2>&1 &
  else
    nohup "$STAGE_ROOT/run-staging.sh" "$mode" > "$OUT/launch-$mode.log" 2>&1 &
  fi
  local ok=0
  for _ in $(seq 1 120); do
    # Engine G_Printf/Server lines go to etconsole.log; g_log may hold game log only.
    if [ -f "$CONSOLE" ]; then
      if [ "$expected" = "off" ] && grep -q 'Server: radar' "$CONSOLE" && grep -q 'HUD_START' "$CONSOLE" && ! grep -q 'PARAZIT AI: mode=2' "$CONSOLE"; then ok=1; break; fi
      if [ "$expected" = "on" ] && grep -q 'Server: radar' "$CONSOLE" && grep -q 'PARAZIT AI: mode=2' "$CONSOLE" && grep -q 'HUD_START' "$CONSOLE"; then ok=1; break; fi
    fi
    sleep 0.5
  done
  if [ "$ok" != "1" ]; then
    tail -n 40 "$CONSOLE" 2>/dev/null || true
    tail -n 40 "$OUT/launch-$mode.log" 2>/dev/null || true
    die "AI state $mode did not synchronize before measurement (expected $expected)"
  fi
  sleep 2
  verify_bound
  PID="$(stage_pid || true)"; [ -n "$PID" ] || die "Staging process not running"
  echo "SYNCED mode=$mode expected=$expected pid=$PID port=$PORT loopback=yes" | tee "$OUT/sync-$mode.txt"
}
sample() {
  local label="$1" seconds="$2"
  python3 - "$PID" "$label" "$seconds" "$OUT/$label.csv" > "$OUT/$label-summary.txt" <<'PY'
import os, sys, time, statistics, json
pid, label, seconds, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
def cpu_ticks():
    with open(f"/proc/{pid}/stat") as f: p = f.read().split()
    return int(p[13]) + int(p[14])
def rss_kb():
    with open(f"/proc/{pid}/status") as f:
        for line in f:
            if line.startswith("VmRSS:"): return int(line.split()[1])
    return 0
def load1():
    with open("/proc/loadavg") as f: return float(f.read().split()[0])
clk = os.sysconf("SC_CLK_TCK")
rows = []; cpu_samples = []
prev_t, prev_ticks = time.monotonic(), cpu_ticks()
end = prev_t + seconds
while time.monotonic() < end:
    time.sleep(1)
    now, ticks = time.monotonic(), cpu_ticks()
    dt = max(now - prev_t, 1e-6)
    cpu = 100.0 * (ticks - prev_ticks) / clk / dt
    prev_t, prev_ticks = now, ticks
    l = load1(); r = rss_kb(); cpu_samples.append(cpu)
    rows.append((int(time.time()), label, round(cpu, 1), r, l))
    if l > 8.0 or (len(rows) > 5 and sum(r[2] for r in rows[-5:]) / 5 > 95 and l > 4.0):
        with open(out, "w") as f:
            f.write("timestamp,label,cpu_percent,rss_kb,load1\n")
            for row in rows: f.write(",".join(map(str,row))+"\n")
        print("ABORT production/load safety threshold"); sys.exit(3)
    with open("/proc/meminfo") as f: mem = dict(line.split(":",1) for line in f if ":" in line)
    avail = int(next(v for k,v in mem.items() if k.strip()=="MemAvailable").split()[0])
    if avail < 524288: print("ABORT MemAvailable<512MiB"); sys.exit(3)
with open(out, "w") as f:
    f.write("timestamp,label,cpu_percent,rss_kb,load1\n")
    for row in rows: f.write(",".join(map(str,row))+"\n")
summary = {"label": label, "seconds": seconds, "samples": len(rows), "cpu_avg": round(statistics.mean(cpu_samples),2) if cpu_samples else 0,
           "cpu_max": round(max(cpu_samples),2) if cpu_samples else 0, "rss_max_kb": max(r[3] for r in rows) if rows else 0,
           "load1_max": max(r[4] for r in rows) if rows else 0}
print(json.dumps(summary)); open(out+".json","w").write(json.dumps(summary))
PY
  cat "$OUT/$label-summary.txt"
}
# Require existing staging marker and no production action.
[ -f "$STAGE_ROOT/.complete" ] || die "Staging not prepared with deploy-isolated-staging.sh"
echo "Sequential benchmark output: $OUT"
# Test A: 12 Omni-bot bots expected in staging configuration; AI genuinely OFF.
start_synced ai-off off
sample "A-ai-disabled" "$SAMPLE_SECONDS"
cp -f "$PERF" "$OUT/A-ai-disabled-perf.jsonl" 2>/dev/null || true
# Test B: AI genuinely ON (worker started, no player requests).
start_synced ai-on on
sample "B-ai-idle" "$SAMPLE_SECONDS"
cp -f "$PERF" "$OUT/B-ai-idle-perf.jsonl" 2>/dev/null || true
# Tests C-E: keep AI ON and synchronize with real client requests using the
# remote-client WireGuard UDP tunnel documented in PHYSICAL_SERVER_VALIDATION.md / wireguard/README.md.
echo "AI ON synchronized for Tests C-E (active human chat, Funny Bot AI, multiple players)."
echo "Operator connects remote clients via staging-only WireGuard UDP tunnel to 10.77.0.1:27961 (not SSH -L, TCP-only)."
echo "After C-E, collect AI latency and frame-time p95/p99:"
echo "  python3 deploy/physical-validation/report-percentiles.py $OUT $STAGE_ROOT/server/parazit/parazit-perf.jsonl $CONSOLE"
echo "Keep staging running for >= 60 minutes, then sample final 60-minute stability window."
