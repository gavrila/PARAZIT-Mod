# Secure UDP transport for PARAZIT staging

## Correction: SSH `-L` cannot carry Enemy Territory gameplay

`ssh -L` forwards TCP streams only. Enemy Territory 2.60b and ET Legacy gameplay uses UDP, so `ssh -p 5525 -L ...:27961` cannot connect a game client. The earlier SSH-tunnel instruction is superseded by this WireGuard design.

## Design (no public 27961 or 11434)

```
Operator PC --WireGuard UDP/51820 (encrypted, operator-IP allowlisted)--> parazit.ro wg0 10.77.0.1
                                                                                 |
                                                         DNAT only inside wg0 -> 127.0.0.1:27961
                                                                                 |
                                                                     staging server loopback
```

- Staging stays bound to `127.0.0.1:27961`; it is **not** bound to any public interface.
- WireGuard listens on UDP `51820` only (not 27961), restricted to the operator's public IP by the existing host firewall. If UDP 51820 cannot be opened, use the alternative SSH IP-tunnel method below instead.
- The AI endpoint `127.0.0.1:11434` is never DNATed, never forwarded and never exposed; only the staging game server uses it locally.
- Client ET 2.60b / ET Legacy connects to **`10.77.0.1:27961`** (the server's WireGuard address), never to a public server port.
- Production `etserver.service` / UDP 27960 is not changed.

## Server preparation (operator, root, review before applying)

1. Install WireGuard tools only if missing: `sudo apt-get update && sudo apt-get install -y wireguard-tools`.
2. Generate the server keypair locally on the server and keep the private key mode 600 under `/etc/wireguard/` (never copy it to the repository or chat):
   ```bash
   sudo install -d -m 700 /etc/wireguard
   umask 077
   sudo sh -c 'wg genkey > /etc/wireguard/wg-staging.key && wg pubkey < /etc/wireguard/wg-staging.key > /etc/wireguard/wg-staging.pub'
   sudo cat /etc/wireguard/wg-staging.pub
   ```
3. Generate the client keypair on the operator PC (WireGuard for Windows can do this via "Add tunnel > Add empty tunnel"; keep the client private key local, send only the client public key to the server operator).
4. Run the prepared script on the server with the client public key:
   ```bash
   sudo WG_CLIENT_PUBLIC_KEY='<client-public-key>' \
     bash /tmp/parazit-staging-4.1.0-bundle/scripts/wireguard/server-setup.sh
   ```
   The script writes `/etc/wireguard/wg-staging.conf` mode 600, configures `wg0` `10.77.0.1/32`, adds DNAT inside `wg0` only (`udp/27961 -> 127.0.0.1:27961`), enables `route_localnet` only on `wg0`, and starts `wg-quick@wg-staging`. It refuses to touch production ET and does not modify public firewall rules.
5. Public firewall: add **only** an operator-IP allow rule for UDP 51820 and keep the rest of the firewall as-is. Do not add any public allow for 27961 or 11434. Example (adapt table/chain to the host's existing firewall after `sudo nft list ruleset` or `sudo ufw status verbose`):
   ```bash
   # ufw example, only if ufw is the active firewall:
   sudo ufw allow from <OPERATOR_PUBLIC_IP> to any port 51820 proto udp comment 'PARAZIT staging WireGuard'
   sudo ufw status numbered   # verify 27960/27961/11434 are NOT publicly allowed
   ```
   For nftables, insert the equivalent rule into the existing input chain after reviewing it; do not replace the production firewall.
6. Verify on server:
   ```bash
   sudo wg show
   sudo ss -lunp | grep -E ':(27960|27961|11434|51820)\b' || true
   # expected: 27960 public production; 27961 and 11434 only 127.0.0.1; 51820 on wg/WireGuard
   sudo iptables -t nat -S PREROUTING | grep 27961   # only -i wg0 DNAT to 127.0.0.1
   ```

## Client configuration (operator)

Create `parazit-staging.conf` in WireGuard client:
```ini
[Interface]
PrivateKey = <client-private-key-generated-locally>
Address = 10.77.0.2/32
DNS = 1.1.1.1

[Peer]
PublicKey = <server-public-key-from-/etc/wireguard/wg-staging.pub>
Endpoint = parazit.ro:51820
AllowedIPs = 10.77.0.1/32
PersistentKeepalive = 25
```
Activate the tunnel, verify `ping 10.77.0.1` (optional), then start ET 2.60b / ET Legacy and connect to **`10.77.0.1:27961`**. Only traffic to `10.77.0.1` enters the tunnel; normal internet traffic on the operator PC is unchanged.

## Alternative if UDP 51820 cannot be allowed: SSH IP tunnel (`ssh -w`)

SSH itself is TCP, but OpenSSH `-w` creates a point-to-point IP tunnel (`tun0`) that carries UDP inside SSH without exposing any extra public UDP port. This needs `PermitTunnel yes` in `sshd_config` and TUN support on both sides, and root privileges for interface/route/DNAT setup; Windows OpenSSH needs a TAP/TUN driver. Because it requires changes to sshd and host routing, WireGuard UDP/51820 is preferred. If used, staging must still be reached via server-side DNAT to `127.0.0.1:27961`; do not bind staging publicly.

## Rollback

```bash
sudo wg-quick down wg-staging || true
sudo systemctl disable --now wg-quick@wg-staging || true
sudo rm -f /etc/wireguard/wg-staging.conf
# remove only the operator-IP UDP/51820 firewall rule; leave 27960 production rule untouched
```
Never restart or stop `etserver.service` during tunnel setup/removal.
