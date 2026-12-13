"""Validate the checked-in, reproducible combat media without modifying the checkout."""

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ARSENAL = ("bar_m1918a2", "bazooka_m1", "enfield_no4t", "dp27",
           "mp38", "mp41", "panzerschreck", "beretta_m38a")

ASSETS = {
    "generate_charge_variants.py": tuple(
        f"pak/models/parazit/charges/{name}.{extension}"
        for name in ("alarm", "canvas", "waxed")
        for extension in ("md3", "tga")
    ) + ("pak/sprites/parazit_alarm_hint.tga",),
    "generate_carbine_model.py": (
        "pak/models/parazit/arsenal/m1_carbine.md3",
        "pak/models/parazit/arsenal/m1_carbine_view.md3",
        "pak/models/parazit/arsenal/m1_carbine.tga",
        "pak/models/parazit/arsenal/m1_carbine_icon.tga",
        "pak/sound/parazit/arsenal/carbine_fire.wav",
        "pak/sound/parazit/arsenal/carbine_reload.wav",
    ),
    "generate_wwii_arsenal.py": (
        tuple(f"pak/models/parazit/arsenal/{name}{suffix}" for name in ARSENAL
              for suffix in (".md3", "_view.md3", ".tga", "_icon.tga", "_card.tga"))
        + ("pak/models/parazit/arsenal/m1_carbine_card.tga",)
        + tuple(f"pak/sound/parazit/arsenal/{name}_{kind}.wav" for name in ARSENAL
                for kind in ("fire", "reload"))
        + tuple(f"pak/sound/parazit/arsenal/{name}_{kind}.wav" for name in (*ARSENAL, "carbine")
                for kind in ("far", "dry", "select", "mag_out", "mag_in"))
        + tuple(f"pak/weapons/{name}.weap" for name in (*ARSENAL, "m1_carbine"))
        + tuple(f"pak/models/parazit/arsenal/{name}{suffix}" for name in (*ARSENAL, "m1_carbine")
                for suffix in ("_hands.md3", "_anim.cfg"))
        + tuple(f"pak/models/parazit/arsenal/{name}_magazine.md3" for name in (*ARSENAL,"m1_carbine")
                if name not in ("bazooka_m1", "panzerschreck"))
        + tuple(f"pak/models/parazit/arsenal/{name}_view_magazine.md3"
                for name in ("bar_m1918a2", "dp27", "mp38", "mp41", "beretta_m38a"))
        + tuple(f"pak/models/parazit/arsenal/{name}_projectile.md3"
                for name in ("bazooka_m1", "panzerschreck"))
        + ("pak/models/parazit/arsenal/enfield_no4t_scope.md3", "pak/scripts/parazit_arsenal.shader")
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
