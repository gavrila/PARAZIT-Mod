"""Validate the checked-in, reproducible combat media without modifying the checkout."""

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ASSETS = {
    "generate_charge_variants.py": tuple(
        f"pak/models/parazit/charges/{name}.{extension}"
        for name in ("alarm", "canvas", "waxed")
        for extension in ("md3", "tga")
    ) + ("pak/sprites/parazit_alarm_hint.tga",),
    "generate_explosion_audio.py": (
        "pak/sound/parazit/alarm_trap.wav",
        "pak/sound/parazit/explosion_tail.wav",
    ),
}


def main():
    with tempfile.TemporaryDirectory(prefix="parazit-media-") as directory:
        generated = Path(directory)
        tools = generated / "build-tools"
        tools.mkdir()
        for generator, assets in ASSETS.items():
            copy = tools / generator
            shutil.copyfile(ROOT / "build-tools" / generator, copy)
            for asset in assets:
                (generated / asset).parent.mkdir(parents=True, exist_ok=True)
            subprocess.run([sys.executable, str(copy)], check=True)
            for asset in assets:
                if (ROOT / asset).read_bytes() != (generated / asset).read_bytes():
                    raise SystemExit(f"{asset} is stale; run build-tools/{generator}")
    print(f"Verified {sum(map(len, ASSETS.values()))} generated combat assets")


if __name__ == "__main__":
    main()
