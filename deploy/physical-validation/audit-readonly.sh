#!/usr/bin/env bash
# Read-only production audit for parazit.ro staging preparation.
# Never stops services, never edits files, never prints keys or credentials.
set -euo pipefail
echo "== host =="; hostname; uname -a
echo "== debian =="; cat /etc/debian_version 2>/dev/null || true; cat /etc/os-release 2>/dev/null | head -n 6
echo "== cpu =="; lscpu 2>/dev/null | grep -E 'Model name|Architecture|CPU\(s\)|Thread|Core|Socket|Flags' || true
echo "== avx flags =="; grep -m1 '^flags' /proc/cpuinfo | tr ' ' '\n' | grep -E '^(avx|avx2|avx512f|sse4_2)$' | sort -u || true
echo "== memory =="; free -h
echo "== disk =="; df -h / /opt /var 2>/dev/null || df -h /
echo "== load =="; uptime; cat /proc/loadavg
echo "== processes =="; ps -eo pid,user,%cpu,%mem,rss,comm,args --sort=-%cpu | grep -Ei 'etlded|etl|ollama|llama-server|et-server|parazit' | grep -v grep || true
echo "== listening ports =="; (ss -lntup 2>/dev/null || netstat -lntup 2>/dev/null || true) | sed -n '1,120p'
echo "== directories =="; for d in /opt /srv /home/etserver /var/lib/parazit /etc/systemd/system; do [ -e "$d" ] && echo "-- $d" && ls -ld "$d" 2>/dev/null; done
echo "== services =="; (systemctl list-units --type=service --all 2>/dev/null | grep -Ei 'et|parazit|ollama|llama' || true) | sed -n '1,100p'
echo "== ollama =="; if command -v ollama >/dev/null 2>&1; then ollama --version 2>&1 || true; ollama list 2>&1 || true; else echo "ollama not installed"; fi
echo "== llama.cpp =="; command -v llama-server || true; find /opt /usr/local/bin /home -maxdepth 4 -type f -name 'llama-server' -o -name 'llama-cli' 2>/dev/null | head -n 20 || true
echo "== staging path check =="; if [ -e /opt/parazit-staging-4.1.0 ]; then echo "staging path exists"; ls -ld /opt/parazit-staging-4.1.0; else echo "staging path free"; fi
echo "== staging port check =="; (ss -lunp 2>/dev/null || true) | grep -E ':27961\b' || echo "udp/27961 free"
echo "READ_ONLY_AUDIT_DONE"
