"""Generate the original PARAZIT round-ready announcer cue."""

from pathlib import Path
import math
import struct
import wave

ROOT = Path(__file__).resolve().parents[1]
RATE = 22050


def main():
    samples = bytearray()
    notes = ((392.0, 0.0), (523.25, 0.18), (783.99, 0.38))
    length = int(RATE * 0.92)
    for i in range(length):
        t = i / RATE
        value = 0.0
        for frequency, start in notes:
            local = t - start
            if 0.0 <= local < 0.42:
                attack = min(local / 0.012, 1.0)
                release = min((0.42 - local) / 0.12, 1.0)
                envelope = attack * release * math.exp(-1.8 * local)
                value += envelope * (
                    0.62 * math.sin(math.tau * frequency * local)
                    + 0.16 * math.sin(math.tau * frequency * 2.01 * local)
                )
        samples.extend(struct.pack("<h", round(8200 * value)))

    output = ROOT / "pak/sound/parazit/announcer_ready.wav"
    with wave.open(str(output), "wb") as track:
        track.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        track.writeframes(samples)


if __name__ == "__main__":
    main()
