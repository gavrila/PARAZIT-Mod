#!/usr/bin/env python3
"""Send one or more RCON commands to the isolated staging UDP port 27961.

Reads the staging-only rconpassword from the mode-600 staging base config; never
prints the password. Intended for operator/validation use on parazit.ro.
"""
import re
import socket
import sys

CFG = "/opt/parazit-staging-4.1.0/server/parazit/staging-4.1.0.cfg"
text = open(CFG, encoding="utf-8").read()
match = re.search(r'^set\s+rconpassword\s+"([^"]+)"', text, re.M)
if not match:
    raise SystemExit("staging rconpassword not found")
password = match.group(1)
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.settimeout(1.5)
sock.connect(("127.0.0.1", 27961))
for command in sys.argv[1:] or ["status"]:
    sock.send(b"\xff\xff\xff\xff" + f"rcon {password} {command}".encode())
    chunks = []
    try:
        while True:
            data = sock.recv(65535)
            chunks.append(data)
            sock.settimeout(0.15)
    except socket.timeout:
        pass
    sock.settimeout(1.5)
    output = b"".join(chunks).decode("utf-8", "replace")
    output = output.replace("????print", "").replace("\x00", "")
    print(output)
