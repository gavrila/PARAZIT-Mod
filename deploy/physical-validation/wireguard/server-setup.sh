#!/usr/bin/env bash
# Prepare a staging-only WireGuard tunnel on parazit.ro. Operator-run as root ONLY.
# Does not modify eSERVER production files, UDP 27960, or public firewall rules.
set -euo pipefail
WG_IF="${WG_IF:-wg-staging}"
WG_PORT="${WG_PORT:-51820}"
WG_SERVER_IP="${WG_SERVER_IP:-10.77.0.1}"
WG_CLIENT_IP="${WG_CLIENT_IP:-10.77.0.2}"
WG_DIR="${WG_DIR:-/etc/wireguard}"
STAGE_PORT="${STAGE_PORT:-27961}"
[ "$(id -u)" = "0" ] || { echo "Run as root (operator)"; exit 1; }
command -v wg >/dev/null || { echo "Install wireguard-tools first: apt-get install -y wireguard-tools"; exit 1; }
: "${WG_CLIENT_PUBLIC_KEY:?Set WG_CLIENT_PUBLIC_KEY to the client public key (never a private key)}"
[[ "$WG_CLIENT_PUBLIC_KEY" =~ ^[A-Za-z0-9+/]{42}[AEIMQUYcgkosw048]=$ ]] || { echo "WG_CLIENT_PUBLIC_KEY is not a valid WireGuard public key"; exit 1; }
[ "$STAGE_PORT" = "27961" ] || { echo "Refusing staging port other than 27961"; exit 1; }
if [ -f "$WG_DIR/$WG_IF.conf" ]; then echo "Refusing to overwrite existing $WG_DIR/$WG_IF.conf"; exit 1; fi
if (ss -lunp 2>/dev/null || true) | grep -qE ":${WG_PORT}\b"; then echo "UDP $WG_PORT already in use; refusing"; exit 1; fi
install -d -m 700 "$WG_DIR"
umask 077
if [ ! -f "$WG_DIR/wg-$WG_IF.key" ]; then wg genkey > "$WG_DIR/wg-$WG_IF.key"; wg pubkey < "$WG_DIR/wg-$WG_IF.key" > "$WG_DIR/wg-$WG_IF.pub"; fi
SERVER_PRIVATE="$(cat "$WG_DIR/wg-$WG_IF.key")"
cat > "$WG_DIR/$WG_IF.conf" <<EOF
[Interface]
Address = $WG_SERVER_IP/32
ListenPort = $WG_PORT
PrivateKey = $SERVER_PRIVATE
# DNAT only packets arriving through this WireGuard interface to loopback staging.
PostUp = sysctl -w net.ipv4.conf.%i.route_localnet=1; iptables -t nat -A PREROUTING -i %i -p udp --dport $STAGE_PORT -j DNAT --to-destination 127.0.0.1:$STAGE_PORT; iptables -A INPUT -i %i -p udp --dport $STAGE_PORT -j ACCEPT
PostDown = iptables -D INPUT -i %i -p udp --dport $STAGE_PORT -j ACCEPT 2>/dev/null || true; iptables -t nat -D PREROUTING -i %i -p udp --dport $STAGE_PORT -j DNAT --to-destination 127.0.0.1:$STAGE_PORT 2>/dev/null || true

[Peer]
PublicKey = $WG_CLIENT_PUBLIC_KEY
AllowedIPs = $WG_CLIENT_IP/32
EOF
chmod 600 "$WG_DIR/$WG_IF.conf" "$WG_DIR/wg-$WG_IF.key"
wg-quick up "$WG_DIR/$WG_IF.conf"
systemctl enable "wg-quick@$WG_IF" >/dev/null 2>&1 || true
echo "WireGuard staging tunnel is up on UDP $WG_PORT; server public key:"
cat "$WG_DIR/wg-$WG_IF.pub"
echo "Client connects ET to $WG_SERVER_IP:$STAGE_PORT. Public 27961/11434 remain loopback-only."
echo "Now add ONLY an operator-IP UDP/$WG_PORT allow rule in the existing host firewall; do not open 27961/11434."
