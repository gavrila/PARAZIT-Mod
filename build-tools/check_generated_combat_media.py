"""Validate the checked-in, reproducible combat media without modifying the checkout."""

from pathlib import Path
import hashlib
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ARSENAL = ("bazooka_m1",)

ASSETS = {
    "generate_charge_variants.py": tuple(
        f"pak/models/parazit/charges/{name}.{extension}"
        for name in ("canvas", "waxed")
        for extension in ("md3", "tga")
    ),
    "generate_wwii_arsenal.py": (
        tuple(f"pak/models/parazit/arsenal/{name}{suffix}" for name in ARSENAL
              for suffix in (".md3", "_view.md3", ".tga", "_icon.tga", "_card.tga",
                             "_hands.md3", "_anim.cfg", "_projectile.md3", "_flash.md3", "_flash.tga", "_gloves.md3"))
        + tuple(f"pak/sound/parazit/arsenal/{name}_{kind}.wav" for name in ARSENAL
                for kind in ("reload", "dry", "select", "mag_out", "mag_in"))
        + tuple(f"pak/weapons/{name}.weap" for name in ARSENAL)
        + ("pak/scripts/parazit_arsenal.shader", "pak/models/parazit/arsenal/launcher_gloves.tga")
    ),
    "generate_explosion_audio.py": (
        "pak/sound/parazit/explosion_tail.wav",
    ),
}

IMPORTED_ASSETS = {
    "pak/sound/parazit/arsenal/bazooka_m1_fire.wav": "a875be4bf6e838ea17d64b2264e4b0bc77395572d055f70dbef3921e06be6086",
    "pak/sound/parazit/arsenal/bazooka_m1_far.wav": "69414f39d6b0bee879d3374f76f99e643a2d945ee6d69fdc1acf85fc0f65b068",
}


def main():
    for path, digest in IMPORTED_ASSETS.items():
        if hashlib.sha256((ROOT / path).read_bytes()).hexdigest() != digest:
            raise SystemExit(f"{path} differs from the authorized NoQuarter resource")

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
