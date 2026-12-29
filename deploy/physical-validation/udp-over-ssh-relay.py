#!/usr/bin/env python3
"""Encrypted UDP-over-SSH relay for Enemy Territory staging (no public UDP).

Use SSH TCP local forward `ssh -p 5525 -N -L 127.0.0.1:27962:127.0.0.1:27962 root@parazit.ro`.

Server (parazit.ro): python3 udp-over-ssh-relay.py server --listen 127.0.0.1:27962 --peer 127.0.0.1:27961
Client (workstation): python3 udp-over-ssh-relay.py client --listen 127.0.0.1:27965 --peer 127.0.0.1:27962
Then ET 2.60b / ET Legacy connects to 127.0.0.1:27965 (UDP) locally.
Frame: 2-byte big-endian length + UDP payload over the SSH-encrypted TCP stream.
"""
import argparse
import os
import select
import socket
import struct
import threading

DEBUG = bool(os.environ.get("RELAY_DEBUG"))


def debug(*args):
    if DEBUG:
        print(*args, flush=True)


def send_frame(conn, payload):
    conn.sendall(struct.pack("!H", len(payload)) + payload)


def run_server(listen, target):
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
                    buf += chunk
                    while len(buf) >= 2:
                        size = struct.unpack("!H", buf[:2])[0]
                        if len(buf) < 2 + size:
                            break
                        udp.send(buf[2:2 + size])
                        buf = buf[2 + size:]
                if udp in ready:
                    data, _ = udp.recvfrom(65535)
                    send_frame(conn, data)
        except OSError:
            pass
        finally:
            udp.close(); conn.close()

    while True:
        conn, _ = listener.accept()
        conn.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        threading.Thread(target=handle, args=(conn,), daemon=True).start()


def run_client(listen, server):
    lh, lp = listen.rsplit(":", 1); sh, sp = server.rsplit(":", 1)
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    udp.bind((lh, int(lp)))
    print(f"UDP-over-SSH client UDP {listen} -> TCP {server}", flush=True)
    peers = {}
    lock = threading.Lock()

    def pump_tcp(conn, addr):
        buf = b""
        try:
            while True:
                chunk = conn.recv(65535)
                if not chunk:
                    break
                buf += chunk
                while len(buf) >= 2:
                    size = struct.unpack("!H", buf[:2])[0]
                    if len(buf) < 2 + size:
                        break
                    udp.sendto(buf[2:2 + size], addr)
                    debug("client->udp", addr, size)
                    buf = buf[2 + size:]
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
            send_frame(conn, data)
        except OSError:
            with lock:
                peers.pop(addr, None)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode", choices=["server", "client"])
    p.add_argument("--listen", required=True)
    p.add_argument("--peer", required=True, help="server: UDP target; client: TCP server")
    a = p.parse_args()
    if a.mode == "server": run_server(a.listen, a.peer)
    else: run_client(a.listen, a.peer)
