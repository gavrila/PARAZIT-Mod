#!/usr/bin/env bash
# Monitor the isolated staging process for >=60 minutes without touching production.
set -euo pipefail
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
DURATION="${DURATION:-3600}"
INTERVAL="${INTERVAL:-10}"
OUT="${OUT:-$STAGE_ROOT/logs/stability-$(date -u +%Y%m%dT%H%M%SZ)}"
mkdir -p "$(dirname "$OUT")"
stage_pid() {
  local p cwd cmd
  for p in /proc/[0-9]*; do
    [ -r "$p/cmdline" ] || continue
    cwd="$(readlink -f "$p/cwd" 2>/dev/null || true)"
    [ "$cwd" = "$STAGE_ROOT/server" ] || continue
    cmd="$(tr '\0' ' ' < "$p/cmdline" 2>/dev/null || true)"
    case "$cmd" in *etlded*|*etded*) echo "${p#/proc/}"; return 0;; esac
  done
  return 1
}
PID="$(stage_pid || true)"
[ -n "$PID" ] || { echo "Staging not running"; exit 2; }
echo "timestamp,iso,pid,cpu_percent,rss_kb,load1,prod_alive,staging_alive" > "$OUT.csv"
CLK="$(getconf CLK_TCK)"; prev_ticks="$(awk '{print $14+$15}' "/proc/$PID/stat")"; prev_t="$(date +%s.%N)"
START="$(date +%s)"; END=$((START + DURATION)); samples=0; down=0
while [ "$(date +%s)" -lt "$END" ]; do
  sleep "$INTERVAL"
  now="$(date +%s.%N)"; iso="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
  alive=0; cpu=0; rss=0
  if [ -r "/proc/$PID/stat" ]; then
    alive=1
    ticks="$(awk '{print $14+$15}' "/proc/$PID/stat" 2>/dev/null || echo "$prev_ticks")"
    rss="$(awk '/VmRSS/{print $2}' "/proc/$PID/status" 2>/dev/null || echo 0)"
    cpu="$(awk -v dt="$(awk -v a="$now" -v b="$prev_t" 'BEGIN{print a-b}')" -v d="$((ticks-prev_ticks))" -v hz="$CLK" 'BEGIN{printf "%.2f", (dt>0 ? 100*d/hz/dt : 0)}')"
    prev_ticks="$ticks"
  else
    down=1; PID="$(stage_pid || true)"
    if [ -n "$PID" ]; then prev_ticks="$(awk '{print $14+$15}' "/proc/$PID/stat" 2>/dev/null || echo 0)"; fi
  fi
  prev_t="$now"
  load="$(awk '{print $1}' /proc/loadavg)"
  prod="$(pgrep -f '/usr/local/games/enemy-territory' >/dev/null 2>&1 && echo 1 || echo 0)"
  echo "$(date +%s),$iso,$PID,$cpu,$rss,$load,$prod,$alive" >> "$OUT.csv"
  samples=$((samples+1))
  if [ "$down" = "1" ] && [ "$alive" = "0" ]; then
    echo "STAGING_DOWN at $iso" >> "$OUT.summary.txt"
    break
  fi
done
echo "STABILITY_DONE samples=$samples duration_s=$DURATION out=$OUT.csv" | tee "$OUT.summary.txt"
