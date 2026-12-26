#!/usr/bin/env python3
"""Generate PARAZIT-Mod 4.0.0 benchmark SVG charts from measured source data."""
import json
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parents[1]
DATA_PATH = ROOT / "docs/images/4.0.0/benchmarks/source_data.json"
OUT = DATA_PATH.parent
DATA = json.loads(DATA_PATH.read_text(encoding="utf-8"))

BG = "#0b1118"
CARD = "#111a22"
CARD2 = "#0f1620"
GRID = "#243242"
TEXT = "#e6edf3"
MUTED = "#9fb0c0"
RED = "#ff6b6b"
GOLD = "#ffc857"
BLUE = "#4da3ff"
CYAN = "#4de2e6"
GREEN = "#57d68d"
PINK = "#ff7ad9"


def esc(value):
    return escape(str(value))


def wrap(text, width=118):
    words = str(text).split()
    lines, current = [], ""
    for word in words:
        candidate = (current + " " + word).strip()
        if len(candidate) > width and current:
            lines.append(current)
            current = word
        else:
            current = candidate
    if current:
        lines.append(current)
    return lines[:4]


def svg_open(width, height, title):
    return [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}" role="img" aria-label="{esc(title)}">',
        '<style>text{font-family:Segoe UI,Helvetica,Arial,sans-serif} .mono{font-family:Consolas,Menlo,monospace}</style>',
        f'<rect width="{width}" height="{height}" fill="{BG}"/>',
    ]


def header(lines, title, subtitle):
    lines.append(f'<text x="36" y="42" fill="{TEXT}" font-size="24" font-weight="700">{esc(title)}</text>')
    lines.append(f'<text x="36" y="66" fill="{MUTED}" font-size="12">{esc(subtitle)}</text>')
    lines.append(f'<rect x="36" y="80" width="{948-0}" height="1" fill="{GRID}"/>')


def footer(lines, conditions, width=960, y=468, source=None):
    lines.append(f'<rect x="36" y="{y-14}" width="888" height="1" fill="{GRID}"/>')
    wrapped = wrap("Conditions: " + conditions, 132)
    yy = y + 4
    for line in wrapped:
        lines.append(f'<text x="36" y="{yy}" fill="{MUTED}" font-size="10.5">{esc(line)}</text>')
        yy += 14
    if source:
        lines.append(f'<text x="36" y="{yy+2}" fill="#7f93a6" font-size="10">Source: {esc(source)}</text>')
        yy += 14
    lines.append(f'<text x="{width-36}" y="{yy+2}" fill="#7f93a6" font-size="10" text-anchor="end">PARAZIT-Mod 4.0.0 · measured data only</text>')


def card(lines, x, y, w, h, fill=CARD):
    lines.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="10" fill="{fill}" stroke="{GRID}"/>')


def write_svg(name, lines):
    lines.append("</svg>")
    path = OUT / name
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote", path.relative_to(ROOT))


def fps_chart():
    d = DATA["fps_frame_time"]
    lines = svg_open(960, 540, "PARAZIT-Mod 4.0.0 client FPS and server frame timing")
    header(lines, "Performance & Stability: FPS and Frame Timing",
           "Real ET:Legacy client + 7 Omni-Bot players on radar; server frame callback sample in milliseconds")
    # Left: client FPS
    card(lines, 36, 100, 420, 330)
    lines.append(f'<text x="56" y="130" fill="{TEXT}" font-size="16" font-weight="600">Client rendering (in-game HUD)</text>')
    lines.append(f'<text x="56" y="182" fill="{GOLD}" font-size="44" font-weight="700">{d["client_fps_min"]}–{d["client_fps_max"]} FPS</text>')
    lines.append(f'<text x="56" y="206" fill="{MUTED}" font-size="12">1024×768 windowed · ET:Legacy 2.86.2 · com_maxfps 125 · 121 FPS observed in match capture, 125 FPS peak</text>')
    # Gauge track 0..140 FPS
    gx, gy, gw, gh = 56, 248, 376, 20
    lines.append(f'<rect x="{gx}" y="{gy}" width="{gw}" height="{gh}" rx="10" fill="{CARD2}" stroke="{GRID}"/>')
    x1 = gx + gw * d["client_fps_min"] / 140
    x2 = gx + gw * d["client_fps_max"] / 140
    lines.append(f'<rect x="{x1:.1f}" y="{gy}" width="{max(4, x2-x1):.1f}" height="{gh}" rx="6" fill="{GREEN}"/>')
    for tick in (0, 35, 70, 105, 140):
        tx = gx + gw * tick / 140
        lines.append(f'<line x1="{tx:.1f}" y1="{gy+gh}" x2="{tx:.1f}" y2="{gy+gh+6}" stroke="{MUTED}"/>')
        lines.append(f'<text x="{tx:.1f}" y="{gy+gh+20}" fill="{MUTED}" font-size="10" text-anchor="middle">{tick}</text>')
    lines.append(f'<text x="56" y="308" fill="{TEXT}" font-size="13">In-game HUD capture:</text>')
    lines.append(f'<text x="56" y="332" fill="{CYAN}" font-size="13">121 FPS at match HUD; 125 FPS at peak (max 125)</text>')
    lines.append(f'<text x="56" y="364" fill="{TEXT}" font-size="13">Server average game FPS: {d["server_avg_game_fps_start"]} → {d["server_avg_game_fps_end"]} /s</text>')
    lines.append(f'<text x="56" y="388" fill="{MUTED}" font-size="12">Configured sv_fps {d["sv_fps"]}; frame pacing target 50 ms.</text>')
    # Right: server frame bars
    card(lines, 476, 100, 448, 330)
    lines.append(f'<text x="496" y="130" fill="{TEXT}" font-size="16" font-weight="600">Server per-frame callback timing (ms)</text>')
    lines.append(f'<text x="496" y="152" fill="{MUTED}" font-size="11">{d["samples"]} samples over {d["window_seconds"]:.0f} s · avg {d["frame_avg_ms"]:.2f} ms · min {d["frame_min_ms"]} ms</text>')
    bars = [("p50", d["frame_p50_ms"], BLUE), ("p95", d["frame_p95_ms"], GOLD),
            ("p99", d["frame_p99_ms"], PINK), ("max", d["frame_max_ms"], RED)]
    base_x, base_y, plot_w, plot_h = 520, 180, 360, 200
    max_v = 80
    for val in (0, 20, 40, 60, 80):
        yy = base_y + plot_h - plot_h * val / max_v
        lines.append(f'<line x1="{base_x}" y1="{yy:.1f}" x2="{base_x+plot_w}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{base_x-10}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val}</text>')
    target_y = base_y + plot_h - plot_h * 50 / max_v
    lines.append(f'<line x1="{base_x}" y1="{target_y:.1f}" x2="{base_x+plot_w}" y2="{target_y:.1f}" stroke="{GREEN}" stroke-width="1.5" stroke-dasharray="6 4"/>')
    lines.append(f'<text x="{base_x+plot_w}" y="{target_y-6:.1f}" fill="{GREEN}" font-size="10" text-anchor="end">50 ms (sv_fps 20)</text>')
    bw = 54
    gap = (plot_w - bw * len(bars)) / (len(bars) + 1)
    for i, (label, value, colour) in enumerate(bars):
        bx = base_x + gap + i * (bw + gap)
        bh = plot_h * value / max_v
        by = base_y + plot_h - bh
        lines.append(f'<rect x="{bx:.1f}" y="{by:.1f}" width="{bw}" height="{bh:.1f}" rx="5" fill="{colour}" opacity="0.9"/>')
        lines.append(f'<text x="{bx+bw/2:.1f}" y="{by-8:.1f}" fill="{TEXT}" font-size="12" font-weight="600" text-anchor="middle">{value} ms</text>')
        lines.append(f'<text x="{bx+bw/2:.1f}" y="{base_y+plot_h+18}" fill="{MUTED}" font-size="11" text-anchor="middle">{label}</text>')
    lines.append(f'<text x="496" y="410" fill="{MUTED}" font-size="11">No steady-state stall observed; max sample {d["frame_max_ms"]} ms.</text>')
    footer(lines, d["conditions"], source="build/runtime-perf-400/evidence/result.json; build/runtime-visual-400/evidence/result.json", y=468)
    write_svg("fps_frame_time.svg", lines)


def cpu_compare_chart():
    d = DATA["cpu_memory_326_vs_340"]
    lines = svg_open(960, 540, "PARAZIT 3.2.6 vs 3.4.0 baseline server CPU")
    header(lines, "Server CPU: 3.2.6 Stable vs 3.4.0 baseline",
           "Measured server-only steady-state CPU (% of 8 logical cores) · 60 s per population · lower is better")
    card(lines, 36, 100, 888, 330)
    base_x, base_y, plot_w, plot_h = 96, 150, 760, 220
    max_v = 3.5
    for val in (0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5):
        yy = base_y + plot_h - plot_h * val / max_v
        lines.append(f'<line x1="{base_x}" y1="{yy:.1f}" x2="{base_x+plot_w}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        label = f"{val:.1f}%" if val else "0"
        lines.append(f'<text x="{base_x-10}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{label}</text>')
    xs = [base_x + plot_w * (i + 0.5) / len(d["bots"]) for i in range(len(d["bots"]))]
    for i, bots in enumerate(d["bots"]):
        lines.append(f'<text x="{xs[i]:.1f}" y="{base_y+plot_h+28}" fill="{MUTED}" font-size="12" text-anchor="middle">{bots} bots</text>')
    def series(values, colour, label, dash=""):
        pts = []
        for i, val in enumerate(values):
            px = xs[i]
            py = base_y + plot_h - plot_h * val / max_v
            pts.append((px, py))
        path = " ".join(("M" if i == 0 else "L") + f"{px:.1f},{py:.1f}" for i, (px, py) in enumerate(pts))
        lines.append(f'<path d="{path}" fill="none" stroke="{colour}" stroke-width="3" {dash} stroke-linejoin="round"/>')
        for i, (px, py) in enumerate(pts):
            lines.append(f'<circle cx="{px:.1f}" cy="{py:.1f}" r="5" fill="{BG}" stroke="{colour}" stroke-width="3"/>')
            label_y = py - 12 if label == "3.4.0" else py + 20
            lines.append(f'<text x="{px:.1f}" y="{label_y:.1f}" fill="{colour}" font-size="11" font-weight="600" text-anchor="middle">{values[i]:.3f}%</text>')
    series(d["cpu_326"], GOLD, "3.2.6")
    series(d["cpu_340"], CYAN, "3.4.0")
    # legend
    lines.append(f'<rect x="70" y="122" width="14" height="4" rx="2" fill="{GOLD}"/><text x="92" y="127" fill="{MUTED}" font-size="11">3.2.6 Stable</text>')
    lines.append(f'<rect x="196" y="122" width="14" height="4" rx="2" fill="{CYAN}"/><text x="218" y="127" fill="{MUTED}" font-size="11">3.4.0 baseline (same server code family)</text>')
    lines.append(f'<text x="896" y="406" fill="{GREEN}" font-size="11" text-anchor="end">Lower 3.4.0 CPU at 32/48/63 bots: -15.8% / -9.8% / -7.6%</text>')
    footer(lines, d["conditions"], source="PARAZIT-3.4.0-Development-Reports/PERFORMANCE_COMPARISON_326_340.md", y=468)
    write_svg("cpu_326_vs_340.svg", lines)


def memory_compare_chart():
    d = DATA["cpu_memory_326_vs_340"]
    lines = svg_open(960, 540, "PARAZIT 3.2.6 vs 3.4.0 baseline server private RAM")
    header(lines, "Server Private Memory: 3.2.6 Stable vs 3.4.0 baseline",
           "Average private committed memory (MB) by Omni-Bot population · 60 s steady-state samples")
    card(lines, 36, 100, 888, 330)
    base_x, base_y, plot_w, plot_h = 96, 164, 760, 200
    min_v, max_v = 240, 280
    for val in (240, 250, 260, 270, 280):
        yy = base_y + plot_h - plot_h * (val - min_v) / (max_v - min_v)
        lines.append(f'<line x1="{base_x}" y1="{yy:.1f}" x2="{base_x+plot_w}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{base_x-10}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val} MB</text>')
    groups = len(d["bots"])
    group_w = plot_w / groups
    bar_w = 54
    colours = (GOLD, CYAN)
    for i, bots in enumerate(d["bots"]):
        gx = base_x + i * group_w + group_w / 2
        for j, key in enumerate(("private_ram_326_mb", "private_ram_340_mb")):
            val = d[key][i]
            bh = plot_h * (val - min_v) / (max_v - min_v)
            bx = gx - bar_w - 6 + j * (bar_w + 12)
            by = base_y + plot_h - bh
            lines.append(f'<rect x="{bx:.1f}" y="{by:.1f}" width="{bar_w}" height="{bh:.1f}" rx="5" fill="{colours[j]}" opacity="0.92"/>')
            lines.append(f'<text x="{bx+bar_w/2:.1f}" y="{by-8:.1f}" fill="{TEXT}" font-size="11" font-weight="600" text-anchor="middle">{val:.1f}</text>')
        lines.append(f'<text x="{gx:.1f}" y="{base_y+plot_h+28}" fill="{MUTED}" font-size="12" text-anchor="middle">{bots} bots</text>')
    lines.append(f'<rect x="70" y="126" width="12" height="12" rx="2" fill="{GOLD}"/><text x="90" y="136" fill="{MUTED}" font-size="11">3.2.6 Stable private RAM</text>')
    lines.append(f'<rect x="280" y="126" width="12" height="12" rx="2" fill="{CYAN}"/><text x="300" y="136" fill="{MUTED}" font-size="11">3.4.0 baseline private RAM</text>')
    lines.append(f'<text x="896" y="406" fill="{MUTED}" font-size="11" text-anchor="end">Private committed memory is effectively identical (≤0.6 MB difference at every population).</text>')
    footer(lines, d["conditions"], source="PARAZIT-3.4.0-Development-Reports/PERFORMANCE_COMPARISON_326_340.md", y=468)
    write_svg("memory_326_vs_340.svg", lines)


def stress_chart():
    d = DATA["stress_400"]
    lines = svg_open(960, 540, "PARAZIT 4.0.0 progressive Omni-Bot stress scaling")
    header(lines, "4.0.0 Progressive Omni-Bot Stress: CPU and RSS",
           "Stages 8 / 16 / 32 / 48 / 60 / 63 bots + 1 real client · 35 s stages (final 180 s) · 0 bad lines, 0 reliable overflows")
    # Left CPU panel
    card(lines, 36, 100, 430, 330)
    lines.append(f'<text x="56" y="128" fill="{TEXT}" font-size="15" font-weight="600">Max server CPU (% host)</text>')
    bx, by, pw, ph = 72, 160, 360, 195
    max_cpu = 40
    for val in (0, 10, 20, 30, 40):
        yy = by + ph - ph * val / max_cpu
        lines.append(f'<line x1="{bx}" y1="{yy:.1f}" x2="{bx+pw}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{bx-8}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val}%</text>')
    n = len(d["stages"])
    step = pw / n
    bw = 30
    for i, stage in enumerate(d["stages"]):
        val = d["max_cpu_pct"][i]
        bh = ph * val / max_cpu
        x = bx + i * step + (step - bw) / 2
        y = by + ph - bh
        colour = GOLD if i < 5 else CYAN
        lines.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{bw}" height="{bh:.1f}" rx="4" fill="{colour}" opacity="0.9"/>')
        lines.append(f'<text x="{x+bw/2:.1f}" y="{y-6:.1f}" fill="{TEXT}" font-size="10" text-anchor="middle">{val}%</text>')
        lines.append(f'<text x="{x+bw/2:.1f}" y="{by+ph+17}" fill="{MUTED}" font-size="9.5" text-anchor="middle">{stage}</text>')
    lines.append(f'<text x="56" y="412" fill="{MUTED}" font-size="10">Worst hitch: 883 ms at deliberate map_restart under 32 bots; no steady-state hitches.</text>')
    # Right RSS panel
    card(lines, 486, 100, 438, 330)
    lines.append(f'<text x="506" y="128" fill="{TEXT}" font-size="15" font-weight="600">Max server RSS (MB)</text>')
    bx2, by2, pw2, ph2 = 528, 160, 366, 195
    min_rss, max_rss = 100, 170
    for val in (100, 120, 140, 160):
        yy = by2 + ph2 - ph2 * (val - min_rss) / (max_rss - min_rss)
        lines.append(f'<line x1="{bx2}" y1="{yy:.1f}" x2="{bx2+pw2}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{bx2-8}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val}</text>')
    step2 = pw2 / n
    for i, stage in enumerate(d["stages"]):
        val = d["max_rss_mb"][i]
        bh = ph2 * (val - min_rss) / (max_rss - min_rss)
        x = bx2 + i * step2 + (step2 - bw) / 2
        y = by2 + ph2 - bh
        colour = GREEN if i < 5 else CYAN
        lines.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{bw}" height="{bh:.1f}" rx="4" fill="{colour}" opacity="0.9"/>')
        lines.append(f'<text x="{x+bw/2:.1f}" y="{y-6:.1f}" fill="{TEXT}" font-size="9.5" text-anchor="middle">{val:.1f}</text>')
        lines.append(f'<text x="{x+bw/2:.1f}" y="{by2+ph2+17}" fill="{MUTED}" font-size="9.5" text-anchor="middle">{stage}</text>')
    lines.append(f'<text x="506" y="412" fill="{MUTED}" font-size="10">Min avg game FPS across stages: 20.1–20.7 /s (sv_fps 20).</text>')
    footer(lines, d["conditions"], source="build/runtime-mandatory-400-final/evidence/stress400_summary.json; PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md", y=468)
    write_svg("stress_400_scaling.svg", lines)


def network_chart():
    d = DATA["network"]
    lines = svg_open(960, 540, "PARAZIT 4.0.0 loopback network traffic profile")
    header(lines, "Network Optimization: Loopback Traffic Profile",
           "One real ET:Legacy client + 7 Omni-Bots on radar · UDP proxy measurement · 20 s window")
    card(lines, 36, 100, 430, 330)
    lines.append(f'<text x="56" y="128" fill="{TEXT}" font-size="15" font-weight="600">Throughput (bytes/sec)</text>')
    max_b = 3200
    for i, (label, value, colour) in enumerate((("Client → Server", d["c2s_bytes_per_sec"], GOLD),
                                                ("Server → Client", d["s2c_bytes_per_sec"], CYAN))):
        y = 176 + i * 76
        lines.append(f'<text x="56" y="{y}" fill="{MUTED}" font-size="11">{label}</text>')
        lines.append(f'<rect x="56" y="{y+10}" width="350" height="22" rx="8" fill="{CARD2}" stroke="{GRID}"/>')
        lines.append(f'<rect x="56" y="{y+10}" width="{350*value/max_b:.1f}" height="22" rx="8" fill="{colour}"/>')
        lines.append(f'<text x="416" y="{y+26}" fill="{TEXT}" font-size="12" font-weight="600" text-anchor="end">{value:,.1f} B/s</text>')
    lines.append(f'<text x="56" y="336" fill="{GREEN}" font-size="13" font-weight="600">Total: {d["c2s_bytes_per_sec"]+d["s2c_bytes_per_sec"]:,.1f} B/s (~{(d["c2s_bytes_per_sec"]+d["s2c_bytes_per_sec"])/1024:.2f} KB/s)</text>')
    lines.append(f'<text x="56" y="362" fill="{MUTED}" font-size="11">Packet rate: {d["c2s_packets_per_sec"]:.0f} c2s pkt/s · {d["s2c_packets_per_sec"]:.0f} s2c pkt/s</text>')
    lines.append(f'<text x="56" y="384" fill="{MUTED}" font-size="11">Server→client is 20 updates/s, matching sv_fps 20.</text>')
    lines.append(f'<text x="56" y="406" fill="{MUTED}" font-size="11">Captured: {d["c2s_packets"]:,} c2s + {d["s2c_packets"]} s2c packets in {d["window_seconds"]:.2f} s.</text>')
    card(lines, 486, 100, 438, 330)
    lines.append(f'<text x="506" y="128" fill="{TEXT}" font-size="15" font-weight="600">Packet size distribution</text>')
    lines.append(f'<text x="506" y="190" fill="{GOLD}" font-size="42" font-weight="700">{d["s2c_avg_packet_bytes"]:.1f} B</text>')
    lines.append(f'<text x="506" y="214" fill="{MUTED}" font-size="12">average server → client datagram</text>')
    lines.append(f'<text x="506" y="270" fill="{CYAN}" font-size="30" font-weight="700">{d["s2c_max_packet_bytes"]} B</text>')
    lines.append(f'<text x="506" y="292" fill="{MUTED}" font-size="12">maximum observed server → client datagram</text>')
    lines.append(f'<text x="506" y="346" fill="{TEXT}" font-size="12">Snapshot + reliable-command aggregate</text>')
    lines.append(f'<text x="506" y="368" fill="{MUTED}" font-size="11">Not broken down by packet type; no packet loss in this sample.</text>')
    lines.append(f'<text x="506" y="398" fill="{GREEN}" font-size="11">Separate 25 s fault run: 3% loss + 5% reorder held client connected; 0 bad lines.</text>')
    footer(lines, d["conditions"] + " Separate fault-injection run: build/runtime-packet-faults-400/evidence/result.json (3% loss, 5% reorder, 25 s, client/server alive).",
           source="build/runtime-perf-400/evidence/result.json; build/runtime-packet-faults-400/evidence/result.json", y=468)
    write_svg("network_traffic.svg", lines)


def memory_stability_chart():
    d = DATA["memory_stability"]
    lines = svg_open(960, 540, "PARAZIT 4.0.0 server memory stability across map restarts")
    header(lines, "Server Memory Stability Across Map Restarts",
           "Windows process memory (MB) · isolated 4.0.0 server + real client + 7 bots · 20 s profile + 3 × map_restart")
    # Left private
    card(lines, 36, 100, 430, 330)
    lines.append(f'<text x="56" y="128" fill="{TEXT}" font-size="15" font-weight="600">Server private memory (MB)</text>')
    bx, by, pw, ph = 76, 168, 360, 180
    min_v, max_v = 241.8, 242.8
    for val in (242.0, 242.2, 242.4, 242.6, 242.8):
        yy = by + ph - ph * (val - min_v) / (max_v - min_v)
        lines.append(f'<line x1="{bx}" y1="{yy:.1f}" x2="{bx+pw}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{bx-8}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val:.1f}</text>')
    xs = [bx + pw * i / (len(d["labels"]) - 1) for i in range(len(d["labels"]))]
    pts = [(xs[i], by + ph - ph * (d["server_private_mb"][i] - min_v) / (max_v - min_v)) for i in range(len(xs))]
    lines.append('<path d="' + " ".join(("M" if i == 0 else "L") + f"{x:.1f},{y:.1f}" for i, (x, y) in enumerate(pts)) + f'" fill="none" stroke="{GOLD}" stroke-width="3"/>')
    for i, (x, y) in enumerate(pts):
        lines.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="5" fill="{BG}" stroke="{GOLD}" stroke-width="3"/>')
        lines.append(f'<text x="{x:.1f}" y="{y-11:.1f}" fill="{TEXT}" font-size="10.5" text-anchor="middle">{d["server_private_mb"][i]:.2f}</text>')
        lines.append(f'<text x="{x:.1f}" y="{by+ph+20}" fill="{MUTED}" font-size="9" text-anchor="middle">{d["labels"][i]}</text>')
    lines.append(f'<text x="56" y="408" fill="{MUTED}" font-size="11">Net change across profile + 3 restarts: +0.15 MB (242.31 → 242.46).</text>')
    # Right working set
    card(lines, 486, 100, 438, 330)
    lines.append(f'<text x="506" y="128" fill="{TEXT}" font-size="15" font-weight="600">Server working set (MB)</text>')
    bx2, by2, pw2, ph2 = 526, 168, 370, 180
    min_w, max_w = 100.5, 102.5
    for val in (100.5, 101.0, 101.5, 102.0, 102.5):
        yy = by2 + ph2 - ph2 * (val - min_w) / (max_w - min_w)
        lines.append(f'<line x1="{bx2}" y1="{yy:.1f}" x2="{bx2+pw2}" y2="{yy:.1f}" stroke="{GRID}" stroke-dasharray="3 5"/>')
        lines.append(f'<text x="{bx2-8}" y="{yy+4:.1f}" fill="{MUTED}" font-size="10" text-anchor="end">{val:.1f}</text>')
    xs2 = [bx2 + pw2 * i / (len(d["labels"]) - 1) for i in range(len(d["labels"]))]
    pts2 = [(xs2[i], by2 + ph2 - ph2 * (d["server_working_set_mb"][i] - min_w) / (max_w - min_w)) for i in range(len(xs2))]
    lines.append('<path d="' + " ".join(("M" if i == 0 else "L") + f"{x:.1f},{y:.1f}" for i, (x, y) in enumerate(pts2)) + f'" fill="none" stroke="{CYAN}" stroke-width="3"/>')
    for i, (x, y) in enumerate(pts2):
        lines.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="5" fill="{BG}" stroke="{CYAN}" stroke-width="3"/>')
        lines.append(f'<text x="{x:.1f}" y="{y-11:.1f}" fill="{TEXT}" font-size="10.5" text-anchor="middle">{d["server_working_set_mb"][i]:.2f}</text>')
        lines.append(f'<text x="{x:.1f}" y="{by2+ph2+20}" fill="{MUTED}" font-size="9" text-anchor="middle">{d["labels"][i]}</text>')
    lines.append(f'<text x="506" y="408" fill="{MUTED}" font-size="11">Client private memory: {d["client_private_mb_start"]:.2f} → {d["client_private_mb_end"]:.2f} MB.</text>')
    footer(lines, d["conditions"], source="build/runtime-perf-400/evidence/result.json", y=468)
    write_svg("memory_stability.svg", lines)


def capacity_chart():
    d = DATA["server_capacity"]
    lines = svg_open(960, 540, "PARAZIT 4.0.0 server capacity 63 bots plus one human")
    header(lines, "Server Capacity: 63 Omni-Bots + 1 Real Client",
           "Accepted capacity on ET:Legacy 2.86.2 with Omni-Bot 0.93 · 64/64 slots occupied in final 180 s stage")
    card(lines, 36, 100, 888, 330)
    lines.append(f'<text x="56" y="132" fill="{TEXT}" font-size="16" font-weight="600">Final stress population: 64 / 64 connected clients</text>')
    bx, by, bw, bh = 56, 158, 848, 44
    seg = bw / d["slots"]
    lines.append(f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="10" fill="{CARD2}" stroke="{GRID}"/>')
    bot_w = seg * d["bots"]
    lines.append(f'<rect x="{bx}" y="{by}" width="{bot_w:.1f}" height="{bh}" rx="8" fill="{GOLD}"/>')
    lines.append(f'<rect x="{bx+bot_w:.1f}" y="{by}" width="{seg*d["humans"]:.1f}" height="{bh}" rx="8" fill="{CYAN}"/>')
    lines.append(f'<text x="{bx+bot_w/2:.1f}" y="{by+28}" fill="#17212b" font-size="14" font-weight="700" text-anchor="middle">63 Omni-Bot 0.93 players</text>')
    lines.append(f'<text x="{bx+bot_w+seg/2:.1f}" y="{by+28}" fill="#17212b" font-size="11" font-weight="700" text-anchor="middle">+1</text>')
    lines.append(f'<text x="{bx+bot_w+seg/2:.1f}" y="{by+64}" fill="{CYAN}" font-size="11" text-anchor="middle">Real ET:Legacy client</text>')
    stats = [
        ("64 / 64", "connected clients", GREEN),
        ("180 s", "final steady-state stage", BLUE),
        ("0", "reliable-command overflows", GOLD),
        ("0", "bad/error log lines", PINK),
    ]
    for i, (big, label, colour) in enumerate(stats):
        x = 56 + i * 214
        lines.append(f'<rect x="{x}" y="250" width="198" height="92" rx="9" fill="{CARD2}" stroke="{GRID}"/>')
        lines.append(f'<text x="{x+16}" y="290" fill="{colour}" font-size="25" font-weight="700">{big}</text>')
        lines.append(f'<text x="{x+16}" y="316" fill="{MUTED}" font-size="10.5">{label}</text>')
    lines.append(f'<text x="56" y="386" fill="{TEXT}" font-size="12">64th pure server-only Omni-Bot request: engine refused with <tspan fill="{RED}" font-family="Consolas,monospace">No free slots!</tspan> — accepted capacity is 63 bots + 1 human; no engine limits changed.</text>')
    lines.append(f'<text x="56" y="410" fill="{MUTED}" font-size="11">Final stage RSS max {d["final_rss_mb"]:.1f} MB; no duplicate/stale bot slots observed.</text>')
    footer(lines, d["conditions"], source="PARAZIT-4.0.0-Development-Reports/OMNIBOT_STRESS_TEST.md context; build/runtime-mandatory-400-final/evidence/stress400_summary.json", y=468)
    write_svg("server_capacity.svg", lines)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    fps_chart()
    cpu_compare_chart()
    memory_compare_chart()
    stress_chart()
    network_chart()
    memory_stability_chart()
    capacity_chart()


if __name__ == "__main__":
    main()
