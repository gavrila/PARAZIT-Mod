from pathlib import Path
import math
import random
import struct
import wave

ROOT = Path(__file__).resolve().parents[1]
RATE = 22050


def main():
    noise = random.Random(253)
    filtered = 0.0
    samples = bytearray()
    for i in range(RATE // 2):
        t = i / RATE
        filtered = 0.92 * filtered + 0.08 * noise.uniform(-1.0, 1.0)
        envelope = min(t / 0.006, 1.0) * math.exp(-10.0 * t) * (1.0 - 2.0 * t)
        pulse = math.sin(math.tau * (76.0 * t - 55.0 * t * t))
        samples.extend(struct.pack("<h", round(14500 * envelope * (0.52 * pulse + filtered))))
    with wave.open(str(ROOT / "pak/sound/parazit/explosion_tail.wav"), "wb") as track:
        track.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        track.writeframes(samples)

    alarm = bytearray()
    for i in range(RATE // 3):
        t = i / RATE
        phase = t % 0.105
        envelope = min(phase / 0.005, 1.0) * max(0.0, 1.0 - phase / 0.065)
        tone = math.sin(math.tau * 890.0 * t) + 0.25 * math.sin(math.tau * 1335.0 * t)
        alarm.extend(struct.pack("<h", round(11500 * envelope * tone)))
    with wave.open(str(ROOT / "pak/sound/parazit/alarm_trap.wav"), "wb") as track:
        track.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        track.writeframes(alarm)



if __name__ == "__main__":
    main()
