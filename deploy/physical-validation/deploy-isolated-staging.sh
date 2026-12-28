#!/usr/bin/env bash
# Prepare an isolated PARAZIT-Mod 4.1.0 staging tree on parazit.ro.
# Requires root only for creating the isolated directory/unprivileged user.
# NEVER touches production directories, services, configs or firewall rules.
set -euo pipefail
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
STAGE_USER="${STAGE_USER:-parazit-stage}"
PORT="${PORT:-27961}"
RELEASE_DIR="${RELEASE_DIR:?Set RELEASE_DIR to extracted 4.1.0 Linux release package}"
MEDIA_DIR="${MEDIA_DIR:?Set MEDIA_DIR containing z_prz_2027_sound.pk3 and z_parazit_media.3.2.6.pk3}"
ET_ENGINE_DIR="${ET_ENGINE_DIR:?Set ET_ENGINE_DIR to an ET Legacy/2.60b Linux engine directory}"
if [ -e "$STAGE_ROOT" ]; then echo "Refusing to overwrite existing $STAGE_ROOT"; exit 1; fi
if (ss -lunp 2>/dev/null || true) | grep -qE ":${PORT}\b"; then echo "UDP port $PORT already in use"; exit 1; fi
if ! id "$STAGE_USER" >/dev/null 2>&1; then useradd --system --home-dir "$STAGE_ROOT" --shell /usr/sbin/nologin "$STAGE_USER"; fi
install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT"/{server,client,backup,logs,run}
install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT/server/parazit"
install -d -m 0750 -o "$STAGE_USER" -g "$STAGE_USER" "$STAGE_ROOT/client/parazit"
cp -a "$ET_ENGINE_DIR"/. "$STAGE_ROOT/server/"
cp -a "$RELEASE_DIR"/parazit/* "$STAGE_ROOT/server/parazit/" 2>/dev/null || true
if [ -f "$RELEASE_DIR/parazit-4.1.0.pk3" ]; then cp -a "$RELEASE_DIR/parazit-4.1.0.pk3" "$STAGE_ROOT/server/parazit/"; cp -a "$RELEASE_DIR/parazit-4.1.0.pk3" "$STAGE_ROOT/client/parazit/"; fi
cp -a "$MEDIA_DIR"/z_prz_2027_sound.pk3 "$MEDIA_DIR"/z_parazit_media.3.2.6.pk3 "$STAGE_ROOT/server/parazit/"
cp -a "$MEDIA_DIR"/z_prz_2027_sound.pk3 "$MEDIA_DIR"/z_parazit_media.3.2.6.pk3 "$STAGE_ROOT/client/parazit/"
if [ -f "$RELEASE_DIR/parazit/parazit.cfg" ]; then cp -a "$RELEASE_DIR/parazit/parazit.cfg" "$STAGE_ROOT/server/parazit/parazit.cfg"; else cp -a "$RELEASE_DIR/parazit.cfg" "$STAGE_ROOT/server/parazit/parazit.cfg"; fi
# Generate a fresh staging-only RCON password, never printed or copied from production.
umask 077
STAGE_RCON="$(head -c 24 /dev/urandom | base64 | tr -dc 'A-Za-z0-9' | head -c 24)"
CFG="$STAGE_ROOT/server/parazit/staging-4.1.0.cfg"
cat > "$CFG" <<EOF
// Isolated staging launcher derived from the public 4.1.0 profile.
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
set g_parazitAIAssistant "2"
set g_parazitAIOllama "1"
set g_parazitAIOllamaModel "qwen2.5:1.5b"
set g_parazitAIChat "1"
set g_parazitAIHud "1"
set g_parazitAIHudDuration "60"
set g_parazitAIHudFadeTime "1000"
set g_parazitAIHudScale "0.70"
set g_parazitFunnyBotAIChat "0"
set logfile "2"
set g_log "staging-4.1.0.log"
map radar
EOF
chown -R "$STAGE_USER:$STAGE_USER" "$STAGE_ROOT"
chmod 600 "$CFG"
cat > "$STAGE_ROOT/run-staging.sh" <<EOF
#!/bin/sh
cd "$STAGE_ROOT/server" || exit 1
exec ./etlded +set fs_basepath "$STAGE_ROOT/server" +set fs_homepath "$STAGE_ROOT/server" +set fs_game parazit +set dedicated 1 +exec staging-4.1.0.cfg
EOF
chmod 750 "$STAGE_ROOT/run-staging.sh"; chown "$STAGE_USER:$STAGE_USER" "$STAGE_ROOT/run-staging.sh"
echo "Staging tree prepared at $STAGE_ROOT (UDP $PORT, loopback only, no master/advert)."
echo "RCON is in root-only $CFG; do not copy production credentials."
echo "Run as: sudo -u $STAGE_USER $STAGE_ROOT/run-staging.sh"
