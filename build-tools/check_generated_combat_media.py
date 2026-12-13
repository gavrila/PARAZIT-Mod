"""Validate the checked-in, reproducible combat media without modifying the checkout."""

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ARSENAL = ("bazooka_m1", "panzerschreck")

ASSETS = {
    "generate_charge_variants.py": tuple(
        f"pak/models/parazit/charges/{name}.{extension}"
        for name in ("alarm", "canvas", "waxed")
        for extension in ("md3", "tga")
    ) + ("pak/sprites/parazit_alarm_hint.tga",),
    "generate_wwii_arsenal.py": (
        tuple(f"pak/models/parazit/arsenal/{name}{suffix}" for name in ARSENAL
              for suffix in (".md3", "_view.md3", ".tga", "_icon.tga", "_card.tga",
                             "_hands.md3", "_anim.cfg", "_projectile.md3", "_flash.md3", "_flash.tga", "_gloves.md3"))
        + tuple(f"pak/sound/parazit/arsenal/{name}_{kind}.wav" for name in ARSENAL
                for kind in ("fire", "reload", "far", "dry", "select", "mag_out", "mag_in"))
        + tuple(f"pak/weapons/{name}.weap" for name in ARSENAL)
        + ("pak/scripts/parazit_arsenal.shader", "pak/models/parazit/arsenal/launcher_gloves.tga")
    ),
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
        for generator in ASSETS:
            shutil.copyfile(ROOT / "build-tools" / generator, tools / generator)
        for generator, assets in ASSETS.items():
            for asset in assets:
                (generated / asset).parent.mkdir(parents=True, exist_ok=True)
            subprocess.run([sys.executable, str(tools / generator)], check=True)
            for asset in assets:
                if (ROOT / asset).read_bytes() != (generated / asset).read_bytes():
                    raise SystemExit(f"{asset} is stale; run build-tools/{generator}")
    print(f"Verified {sum(map(len, ASSETS.values()))} generated combat assets")


if __name__ == "__main__":
    main()
