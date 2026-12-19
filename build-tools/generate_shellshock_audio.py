from pathlib import Path
import math
import struct
import wave

ROOT = Path(__file__).resolve().parents[1]
RATE = 22050


def main():
    samples = bytearray()
    length = int(RATE * 1.35)
    for i in range(length):
        t = i / RATE
        attack = min(t / 0.025, 1.0)
        decay = math.exp(-2.3 * t)
        release = min((length - i) / (RATE * 0.18), 1.0)
        tone = 0.58 * math.sin(math.tau * 2860.0 * t)
        overtone = 0.24 * math.sin(math.tau * 4270.0 * t + 0.4)
        shimmer = 0.10 * math.sin(math.tau * 5730.0 * t) * math.sin(math.tau * 7.0 * t)
        value = attack * decay * release * (tone + overtone + shimmer)
        samples.extend(struct.pack("<h", round(7600 * value)))
    with wave.open(str(ROOT / "pak/sound/parazit/shellshock_ring.wav"), "wb") as track:
        track.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        track.writeframes(samples)


if __name__ == "__main__":
    main()
