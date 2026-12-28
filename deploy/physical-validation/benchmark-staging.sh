#!/usr/bin/env bash
# Sequential staging benchmark driver (Tests A-E). Refuses to run unless the
# staging server is bound to loopback port 27961 and production load is safe.
set -euo pipefail
PORT="${PORT:-27961}"
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
OUT="${OUT:-$STAGE_ROOT/logs/benchmark-$(date -u +%Y%m%dT%H%M%SZ)}"
mkdir -p "$OUT"
PID="$(pgrep -f "$STAGE_ROOT/server/etlded" | head -n1 || true)"
if [ -z "$PID" ]; then echo "Staging server not running"; exit 2; fi
if ! (ss -lunp 2>/dev/null || true) | grep -qE "127\.0\.0\.1:${PORT}\b"; then echo "Staging is not loopback:$PORT; refusing benchmark"; exit 2; fi
sample() {
  local label="$1" seconds="$2"
  local end=$((SECONDS+seconds))
  echo "timestamp_epoch,label,cpu_percent,rss_kb,load1" > "$OUT/$label.csv"
  while [ "$SECONDS" -lt "$end" ]; do
    local stat load cpu
    stat=$(awk '{print $14+$15}' "/proc/$PID/stat" 2>/dev/null || echo 0)
    sleep 1
    local stat2; stat2=$(awk '{print $14+$15}' "/proc/$PID/stat" 2>/dev/null || echo "$stat")
    cpu=$(( (stat2-stat) * 100 / 100 ))
    rss=$(awk '/VmRSS/{print $2}' "/proc/$PID/status" 2>/dev/null || echo 0)
    load=$(awk '{print $1}' /proc/loadavg)
    echo "$(date +%s),$label,$cpu,$rss,$load" >> "$OUT/$label.csv"
    # Abort if production load or total memory pressure becomes unsafe.
    awk -v l="$load" 'BEGIN{exit !(l>8.0)}' && { echo "Load > 8.0; aborting staging benchmark"; exit 3; }
    awk '/MemAvailable/{exit !($2<524288)}' /proc/meminfo && { echo "Less than 512 MiB available; aborting"; exit 3; }
  done
}
echo "Starting sequential benchmark at $OUT"
echo "A: 12 bots, AI disabled (operator: set g_parazitAIAssistant 0; restart staging, 12 Omni bots)"
sample "A-ai-disabled" "${SAMPLE_SECONDS:-60}"
echo "B: AI enabled, no player requests (operator: g_parazitAIAssistant 2, g_parazitAIChat 1, restart)"
sample "B-ai-idle" "${SAMPLE_SECONDS:-60}"
echo "C-E: operator sends sequential real client AI requests (memory/general/math/PL/RO/HU), Funny AI chat, then multiple queued players; capture server log timestamps and latency"
echo "Use staging RCON from root-only staging-4.1.0.cfg; never production credentials."
echo "Collect: $OUT/*.csv, staging server log, client screenshots."
