#!/usr/bin/env python3
"""Encrypted UDP-over-SSH relay for Enemy Territory staging (no public UDP).

Two transports are supported:
  * server/client: TCP relay intended for an SSH local forward.
  * server-stdio / client-stdio: framed UDP directly over an SSH command's
    stdin/stdout channel, so it works even when sshd disables TCP forwarding.
    No port 27961/11434 or extra firewall port is exposed; traffic is encrypted
    by the existing SSH session on port 5525.
"""
import argparse
import os
import select
import socket
import struct
import subprocess
import sys
import threading

DEBUG = bool(os.environ.get("RELAY_DEBUG"))


def debug(*args):
    if DEBUG:
        print(*args, flush=True)


def frame(payload):
    return struct.pack("!H", len(payload)) + payload


def parse_frames(buf, callback):
    while len(buf) >= 2:
        size = struct.unpack("!H", buf[:2])[0]
        if len(buf) < 2 + size:
            break
        callback(buf[2:2 + size])
        buf = buf[2 + size:]
    return buf


def run_server_tcp(listen, target):
    lh, lp = listen.rsplit(":", 1); th, tp = target.rsplit(":", 1)
    listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.bind((lh, int(lp))); listener.listen(8)
    print(f"UDP-over-SSH server TCP {listen} -> UDP {target}", flush=True)

    def handle(conn):
        udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        udp.connect((th, int(tp)))
        buf = b""
        try:
            while True:
                ready, _, _ = select.select([conn, udp], [], [], 90)
                if not ready:
                    continue
                if conn in ready:
                    chunk = conn.recv(65535)
                    if not chunk:
                        return
                    buf = parse_frames(buf + chunk, lambda data: udp.send(data))
                if udp in ready:
                    data, _ = udp.recvfrom(65535)
                    conn.sendall(frame(data))
        except OSError:
            pass
        finally:
            udp.close(); conn.close()
    while True:
        conn, _ = listener.accept()
        conn.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        threading.Thread(target=handle, args=(conn,), daemon=True).start()


def run_client_tcp(listen, server):
    lh, lp = listen.rsplit(":", 1); sh, sp = server.rsplit(":", 1)
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    udp.bind((lh, int(lp)))
    print(f"UDP-over-SSH client UDP {listen} -> TCP {server}", flush=True)
    peers = {}
    lock = threading.Lock()

    def pump_tcp(conn, addr):
        buf = b""
        def deliver(data):
            udp.sendto(data, addr)
            debug("client->udp", addr, len(data))
        try:
            while True:
                chunk = conn.recv(65535)
                if not chunk:
                    break
                buf = parse_frames(buf + chunk, deliver)
        except OSError:
            pass
        finally:
            with lock:
                peers.pop(addr, None)
            conn.close()

    while True:
        data, addr = udp.recvfrom(65535)
        debug("local-udp-recv", addr, len(data))
        with lock:
            conn = peers.get(addr)
            if conn is None:
                try:
                    conn = socket.create_connection((sh, int(sp)), timeout=5)
                    conn.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                    debug("tcp-connected", addr)
                except OSError:
                    debug("tcp-connect-failed")
                    continue
                peers[addr] = conn
                threading.Thread(target=pump_tcp, args=(conn, addr), daemon=True).start()
        try:
            conn.sendall(frame(data))
        except OSError:
            with lock:
                peers.pop(addr, None)


def run_server_stdio(target):
    th, tp = target.rsplit(":", 1)
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    udp.connect((th, int(tp)))
    fd = sys.stdin.fileno()
    buf = b""
    debug("stdio server ->", target)
    try:
        while True:
            try:
                ready, _, _ = select.select([fd, udp], [], [], 120)
                if not ready:
                    continue
                if fd in ready:
                    chunk = os.read(fd, 65535)
                    if not chunk:
                        return
                    buf = parse_frames(buf + chunk, lambda data: udp.send(data))
                if udp in ready:
                    data, _ = udp.recvfrom(65535)
                    os.write(sys.stdout.fileno(), frame(data))
            except OSError:
                # Transient ICMP port-unreachable/ECONNREFUSED while the staging
                # server restarts; keep the relay alive instead of crashing.
                continue
    finally:
        udp.close()


def run_client_stdio(listen, ssh_key, ssh_port, ssh_target, remote_script, remote_peer):
    lh, lp = listen.rsplit(":", 1)
    cmd = ["ssh", "-i", ssh_key, "-p", str(ssh_port), "-o", "BatchMode=yes", "-o", "ServerAliveInterval=30",
           ssh_target, f"python3 -u {remote_script} server-stdio --peer {remote_peer}"]
    proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=sys.stderr, bufsize=0)
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    udp.bind((lh, int(lp)))
    client_addr = [None]
    write_lock = threading.Lock()
    print(f"UDP-over-SSH stdio client UDP {listen} -> ssh {ssh_target}:{ssh_port} -> UDP {remote_peer}", flush=True)

    def stdout_pump():
        buf = b""
        while True:
            chunk = proc.stdout.read(65535)
            if not chunk:
                break
            def deliver(data):
                if client_addr[0] is not None:
                    try:
                        udp.sendto(data, client_addr[0])
                    except OSError:
                        return
                    debug("stdio->udp", client_addr[0], len(data))
            buf = parse_frames(buf + chunk, deliver)

    threading.Thread(target=stdout_pump, daemon=True).start()
    try:
        while True:
            try:
                data, addr = udp.recvfrom(65535)
            except OSError as exc:
                # Windows reports ICMP port-unreachable from an earlier reply as
                # WSAECONNRESET on the bound UDP socket; keep the relay alive.
                if isinstance(exc, ConnectionResetError) or getattr(exc, "winerror", None) == 10054:
                    continue
                raise
            if addr[0] != "127.0.0.1":
                continue
            client_addr[0] = addr
            debug("local-udp-recv", addr, len(data))
            if proc.poll() is not None:
                print("SSH relay process exited", proc.returncode, file=sys.stderr, flush=True)
                return
            with write_lock:
                proc.stdin.write(frame(data))
                proc.stdin.flush()
    except (KeyboardInterrupt, BrokenPipeError, OSError):
        pass
    finally:
        try: proc.terminate()
        except Exception: pass


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode", choices=["server", "client", "server-stdio", "client-stdio"])
    p.add_argument("--listen")
    p.add_argument("--peer", default="127.0.0.1:27962", help="server: UDP target; client: TCP server")
    p.add_argument("--ssh-key")
    p.add_argument("--ssh-port", type=int, default=5525)
    p.add_argument("--ssh-target", default="root@parazit.ro")
    p.add_argument("--remote-script", default="/var/tmp/PARAZIT-4.1.0-STAGING-LINUX/scripts/udp-over-ssh-relay.py")
    p.add_argument("--remote-peer", default="127.0.0.1:27961")
    a = p.parse_args()
    if a.mode == "server": run_server_tcp(a.listen, a.peer)
    elif a.mode == "client": run_client_tcp(a.listen, a.peer)
    elif a.mode == "server-stdio": run_server_stdio(a.peer)
    else:
        if not a.listen or not a.ssh_key:
            p.error("client-stdio requires --listen and --ssh-key")
        run_client_stdio(a.listen, a.ssh_key, a.ssh_port, a.ssh_target, a.remote_script, a.remote_peer)
