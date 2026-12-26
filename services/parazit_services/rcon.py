"""Minimal Enemy Territory RCON UDP client (stdlib only)."""
from __future__ import annotations

import socket


class RconError(Exception):
    """Raised when an RCON request cannot be sent or receives no response."""


class RconClient:
    def __init__(self, host: str, port: int, password: str, timeout: float = 1.5):
        self.host = host
        self.port = int(port)
        self._password = password
        self.timeout = float(timeout)

    def __repr__(self) -> str:
        return f"RconClient(host={self.host!r}, port={self.port!r}, password=<redacted>)"

    def command(self, command: str) -> str:
        if not isinstance(command, str) or not command or len(command) > 512:
            raise RconError("invalid RCON command length")
        if any(c in command for c in "\r\n\x00"):
            raise RconError("RCON command contains control characters")
        if not self._password or len(self._password) > 256:
            raise RconError("RCON password is not configured")
        payload = b"\xff\xff\xff\xffrcon " + self._password.encode("utf-8") + b" " + command.encode("utf-8")
        packets = []
        total = 0
        try:
            with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
                sock.settimeout(self.timeout)
                sock.sendto(payload, (self.host, self.port))
                while len(packets) < 16 and total < 65536:
                    try:
                        data, _ = sock.recvfrom(8192)
                    except socket.timeout:
                        break
                    if not data:
                        continue
                    if not data.startswith(b"\xff\xff\xff\xff"):
                        continue
                    body = data[4:]
                    if body.startswith(b"print\n"):
                        body = body[6:]
                    elif body.startswith(b"print\r\n"):
                        body = body[7:]
                    text = body.decode("utf-8", "replace").replace("\x00", "")
                    packets.append(text)
                    total += len(text)
        except OSError as exc:
            raise RconError("RCON transport error") from exc
        if not packets:
            raise RconError("RCON request timed out")
        return "".join(packets)
