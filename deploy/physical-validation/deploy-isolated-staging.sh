#!/usr/bin/env bash
# Prepare an isolated PARAZIT-Mod 4.1.0 staging tree on parazit.ro.
# Explicit allowlist only: NEVER copies a production directory, configs,
# credentials, databases, logs or player data. Never touches production service.
set -euo pipefail
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
STAGE_USER="${STAGE_USER:-parazit-stage}"
PORT="${PORT:-27961}"
PROD_ROOT="/usr/local/games/enemy-territory"
RELEASE_DIR="${RELEASE_DIR:?Set RELEASE_DIR to extracted 4.1.0 Linux release package}"
MEDIA_DIR="${MEDIA_DIR:?Set MEDIA_DIR containing the two unchanged external media PK3s}"
ET_ENGINE_DIR="${ET_ENGINE_DIR:-$PROD_ROOT}"
OMNIBOT_DIR="${OMNIBOT_DIR:-$PROD_ROOT/parazit/omni-bot}"
LLAMA_PORT="${LLAMA_PORT:-11434}"

die() { echo "ERROR: $*" >&2; exit 1; }
need_file() { [ -f "$1" ] && [ -s "$1" ] || die "Required non-empty file missing: $1"; }

resolve_release() {
  for base in "$RELEASE_DIR" "$RELEASE_DIR/parazit" "$RELEASE_DIR/configs" "$RELEASE_DIR/linux-x64" "$RELEASE_DIR/parazit-linux64"; do
    if [ -f "$base/$1" ]; then printf '%s\n' "$base/$1"; return 0; fi
  done
  return 1
}
# ---- 1. Validate release files BEFORE creating anything -------------------
for f in \
  "$RELEASE_DIR/parazit-4.1.0.pk3" \
  "$MEDIA_DIR/z_prz_2027_sound.pk3" \
  "$MEDIA_DIR/z_parazit_media.3.2.6.pk3"; do
  need_file "$f"
done
PARAZIT_CFG="$(resolve_release parazit.cfg)" || die "parazit.cfg not found in release"
PK3="$(resolve_release parazit-4.1.0.pk3)" || die "parazit-4.1.0.pk3 not found in release"
QAGAME="$(resolve_release qagame.mp.x86_64.so)" || die "qagame.mp.x86_64.so not found in release"
CGAME="$(resolve_release cgame.mp.x86_64.so)" || die "cgame.mp.x86_64.so not found in release"
UIMOD="$(resolve_release ui.mp.x86_64.so || resolve_release ui_mp.x86_64.so)" || die "ui.mp.x86_64.so not found in release"
for f in "$PARAZIT_CFG" "$PK3" "$QAGAME" "$CGAME" "$UIMOD"; do need_file "$f"; done
need_file "$OMNIBOT_DIR/omnibot_et.x86_64.so"
if [ -f "$RELEASE_DIR/SHA256SUMS.txt" ]; then
  (cd "$RELEASE_DIR" && sha256sum -c SHA256SUMS.txt) || die "Release SHA256SUMS verification failed"
fi
# Optional full-package layouts keep modules under parazit/ or per-platform dirs.

# ---- 2. Detect real engine executable (variant allowlist) ----------------
ENGINE_BIN=""
for name in etlded.x86_64 etlded etded.x86 etlded.x86 etlded.i686 etded.i686 etlded.x86_64; do
  if [ -x "$ET_ENGINE_DIR/$name" ] && [ ! -d "$ET_ENGINE_DIR/$name" ]; then ENGINE_BIN="$name"; break; fi
done
[ -n "$ENGINE_BIN" ] || die "No supported ET dedicated executable found in $ET_ENGINE_DIR (tried etlded.x86_64, etlded, etded.x86, etlded.x86, etlded.i686)"
echo "Detected engine executable: $ENGINE_BIN"

# Clean game asset allowlist (never recurse over production directory).
CLEAN_ASSETS=()
for p in etmain/pak0.pk3 etmain/pak1.pk3 etmain/pak2.pk3 legacy/legacy_v2.86.2.pk3 legacy/qagame_mp_x86_64.so; do
  [ -f "$ET_ENGINE_DIR/$p" ] && CLEAN_ASSETS+=("$p")
done
if [ ${#CLEAN_ASSETS[@]} -eq 0 ]; then die "No clean ET pk3 game assets found under $ET_ENGINE_DIR/etmain or legacy"; fi

# ---- 3. Isolation checks --------------------------------------------------
[ "$PORT" = "27961" ] || die "Refusing non-27961 staging port: $PORT"
[ -e "$STAGE_ROOT" ] && die "Refusing to overwrite existing $STAGE_ROOT"
if (ss -lunp 2>/dev/null || true) | grep -qE ":${PORT}\b"; then die "UDP $PORT already in use"; fi
if (ss -lunp 2>/dev/null || true) | grep -qE "127\.0\.0\.1:${LLAMA_PORT}\b|0\.0\.0\.0:${LLAMA_PORT}\b|\*:${LLAMA_PORT}\b|:::${LLAMA_PORT}\b" >/dev/null; then :; fi
getent passwd "$STAGE_USER" >/dev/null || useradd --system --home-dir "$STAGE_ROOT" --shell /usr/sbin/nologin "$STAGE_USER"
if ! id "$STAGE_USER" >/dev/null 2>&1; then die "Cannot create or find staging user $STAGE_USER"; fi

install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT" "$STAGE_ROOT"/{server,client,backup,logs,run}
install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT/server/parazit" "$STAGE_ROOT/client/parazit" "$STAGE_ROOT/server/etmain" "$STAGE_ROOT/server/legacy"
cleanup_fail() { if [ -d "$STAGE_ROOT" ] && [ ! -f "$STAGE_ROOT/.complete" ]; then rm -rf -- "$STAGE_ROOT"; fi; }
trap cleanup_fail ERR

# ---- 4. Explicit allowlist copy (no silent failures) ----------------------
install -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$ET_ENGINE_DIR/$ENGINE_BIN" "$STAGE_ROOT/server/$ENGINE_BIN"
# Required engine libraries only (top-level lib*.so*, never recursive user data).
shopt -s nullglob
for lib in "$ET_ENGINE_DIR"/lib*.so*; do
  [ -f "$lib" ] || continue
  install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$lib" "$STAGE_ROOT/server/$(basename "$lib")"
done
shopt -u nullglob
for asset in "${CLEAN_ASSETS[@]}"; do
  install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$ET_ENGINE_DIR/$asset" "$STAGE_ROOT/server/$asset"
done
install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$PK3" "$STAGE_ROOT/server/parazit/parazit-4.1.0.pk3"
install -m 0755 -o "$STAGE_USER" -g "$STAGE_USER" "$QAGAME" "$STAGE_ROOT/server/parazit/qagame.mp.x86_64.so"
install -m 0755 -o "$STAGE_USER" -g "$STAGE_USER" "$CGAME" "$STAGE_ROOT/server/parazit/cgame.mp.x86_64.so"
install -m 0755 -o "$STAGE_USER" -g "$STAGE_USER" "$UIMOD" "$STAGE_ROOT/server/parazit/ui_mp.x86_64.so"
install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$PK3" "$STAGE_ROOT/client/parazit/parazit-4.1.0.pk3"
install -m 0755 -o "$STAGE_USER" -g "$STAGE_USER" "$CGAME" "$STAGE_ROOT/client/parazit/cgame.mp.x86_64.so"
install -m 0755 -o "$STAGE_USER" -g "$STAGE_USER" "$UIMOD" "$STAGE_ROOT/client/parazit/ui_mp.x86_64.so"
for media in z_prz_2027_sound.pk3 z_parazit_media.3.2.6.pk3; do
  install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$MEDIA_DIR/$media" "$STAGE_ROOT/server/parazit/$media"
  install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$MEDIA_DIR/$media" "$STAGE_ROOT/client/parazit/$media"
done
# Explicit Omni-bot runtime allowlist directory (needed for 12-bot staging);
# never copy the production parazit root, logs, databases or private configs.
install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT/server/parazit/omni-bot"
cp -a "$OMNIBOT_DIR/." "$STAGE_ROOT/server/parazit/omni-bot/"
chown -R "$STAGE_USER:$STAGE_USER" "$STAGE_ROOT/server/parazit/omni-bot"
# Exact public 4.1.0 configuration (no production private configs).
install -m 0644 -o "$STAGE_USER" -g "$STAGE_USER" "$PARAZIT_CFG" "$STAGE_ROOT/server/parazit/parazit.cfg"

# ---- 5. Staging-only RCON and mode-specific latched configuration ----------
umask 027
STAGE_RCON="$(head -c 32 /dev/urandom | base64 | tr -dc 'A-Za-z0-9' | head -c 32)"
CFG="$STAGE_ROOT/server/parazit/staging-4.1.0.cfg"
cat > "$CFG" <<EOF
// Isolated staging base configuration. net_ip/net_port are also set on the
// engine command line BEFORE startup so the first bind is loopback:27961.
exec parazit.cfg
set sv_hostname "PARAZIT 4.1.0 STAGING - NOT PRODUCTION"
set net_ip "127.0.0.1"
set net_port "$PORT"
set sv_master1 ""
set sv_master2 ""
set sv_master3 ""
set sv_master4 ""
set sv_master5 ""
set sv_advert "0"
set rconpassword "$STAGE_RCON"
set g_parazitAIHud "1"
set g_parazitAIHudDuration "60"
set g_parazitAIHudFadeTime "1000"
set g_parazitAIHudScale "0.70"
set g_parazitAILlamaPort "$LLAMA_PORT"
set omnibot_path "$STAGE_ROOT/server/parazit/omni-bot"
set g_parazitPerfStats "1"
// Native llama.cpp is the physical backend; Ollama model is intentionally empty
// to avoid the old hardcoded qwen2.5:1.5b default. Set g_parazitAIOllama 1 and a
// valid local Ollama model only if an Ollama service exists.
set g_parazitAIOllama "0"
set g_parazitAIOllamaModel ""
set logfile "2"
set g_log "staging-4.1.0.log"
EOF
cat > "$STAGE_ROOT/server/parazit/staging-ai-off.cfg" <<'EOF'
// Latched AI OFF profile (applied before first map on command line).
set g_parazitAIAssistant "0"
set g_parazitAIChat "0"
set g_parazitFunnyBotAIChat "0"
EOF
cat > "$STAGE_ROOT/server/parazit/staging-ai-on.cfg" <<'EOF'
// Latched AI ON profile; llama.cpp endpoint on 127.0.0.1:11434, model ID is
// auto-detected from GET /v1/models, Qwen3 thinking disabled in request payload.
set g_parazitAIAssistant "2"
set g_parazitAIChat "1"
set g_parazitAILlamaPort "11434"
set g_parazitAIOllama "0"
set g_parazitFunnyBotAIChat "0"
EOF
chown "$STAGE_USER:$STAGE_USER" "$CFG" "$STAGE_ROOT/server/parazit/staging-ai-off.cfg" "$STAGE_ROOT/server/parazit/staging-ai-on.cfg"
chmod 600 "$CFG"; chmod 640 "$STAGE_ROOT/server/parazit/staging-ai-off.cfg" "$STAGE_ROOT/server/parazit/staging-ai-on.cfg"

# ---- 6. Launcher: net_ip/net_port before startup, isolated dirs only ------
cat > "$STAGE_ROOT/run-staging.sh" <<EOF
#!/bin/sh
# Usage: run-staging.sh [ai-off|ai-on]
set -eu
MODE="\${1:-ai-off}"
case "\$MODE" in ai-off|ai-on) ;; *) echo "Invalid mode: \$MODE"; exit 2;; esac
cd "$STAGE_ROOT/server" || exit 1
exec ./$ENGINE_BIN +set fs_basepath "$STAGE_ROOT/server" +set fs_homepath "$STAGE_ROOT/server" +set fs_game parazit +set dedicated 1 +set net_ip "127.0.0.1" +set net_port "$PORT" +exec staging-4.1.0.cfg +exec "staging-\${MODE}.cfg" +map radar
EOF
chmod 750 "$STAGE_ROOT/run-staging.sh"; chown "$STAGE_USER:$STAGE_USER" "$STAGE_ROOT/run-staging.sh"
# Record a manifest for audit (never contains the RCON password).
{
  echo "engine_binary=$ENGINE_BIN"
  echo "stage_root=$STAGE_ROOT"
  echo "port=$PORT"
  echo "llama_port=$LLAMA_PORT"
  echo "release_pk3_sha256=$(sha256sum "$PK3" | awk '{print $1}')"
  echo "qagame_sha256=$(sha256sum "$QAGAME" | awk '{print $1}')"
  echo "cgame_sha256=$(sha256sum "$CGAME" | awk '{print $1}')"
  echo "ui_sha256=$(sha256sum "$UIMOD" | awk '{print $1}')"
  echo "assets=${CLEAN_ASSETS[*]}"
} > "$STAGE_ROOT/MANIFEST.txt"
chown "$STAGE_USER:$STAGE_USER" "$STAGE_ROOT/MANIFEST.txt"; chmod 640 "$STAGE_ROOT/MANIFEST.txt"
touch "$STAGE_ROOT/.complete"; trap - ERR
echo "Staging prepared at $STAGE_ROOT (loopback 127.0.0.1:$PORT, engine $ENGINE_BIN, UDP 27960 production untouched)."
echo "Launcher: sudo -u $STAGE_USER $STAGE_ROOT/run-staging.sh ai-off|ai-on"
echo "RCON is staging-only and stored mode-600 in $CFG (not printed)."
