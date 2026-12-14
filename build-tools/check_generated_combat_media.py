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
              for suffix in ("_icon.tga", "_card.tga", "_flash.md3", "_flash.tga"))
        + tuple(f"pak/sound/parazit/arsenal/{name}_{kind}.wav" for name in ARSENAL
                for kind in ("reload", "dry", "select", "mag_out", "mag_in"))
        + tuple(f"pak/weapons/{name}.weap" for name in ARSENAL)
        + ("pak/scripts/parazit_arsenal.shader",)
    ),
    "generate_explosion_audio.py": (
        "pak/sound/parazit/explosion_tail.wav",
    ),
}

IMPORTED_ASSETS = {
    "pak/icons/parazit_bazooka_hud.tga": "6b5a920232fdbb8164595f4e97651b57997a5b386a187acd8b72a425b5a5faab",
    "pak/icons/parazit_panzerfaust_hud.tga": "472de31ebdf384f5c3755656e0ce5147cb37844444a8738a0ce93415d672f0b3",
    "pak/models/parazit/arsenal/bazooka_m1_view.md3": "aa363aa509d2aad73b531df1f85b7a8ddaed923986bb9404adb62eee925fd0c5",
    "pak/models/parazit/arsenal/bazooka_m1_hands.md3": "39496d1e3d168940c426033e6234b7d6adf84f77412d9a806b4d334988de5473",
    "pak/models/parazit/arsenal/bazooka_m1_gloves.md3": "5890ee20dbfa20171de6113f7f5a9c5434fc376a9eaeb12141d14ff3c091090d",
    "pak/models/parazit/arsenal/bazooka_m1_anim.cfg": "a664531bfeeacf476a5a5314501205becfb7493dacdee62c8623c0b80f6afb5d",
    "pak/models/parazit/arsenal/bazooka_m1.md3": "61d27dd2b1a7caacece7740c84baa7541c91f4c6c08dbac6fb962060f2023ab0",
    "pak/models/parazit/arsenal/bazooka_m1_pickup.md3": "baf693c1475ade099853bcf8b4f82bb8f97ff6123b46b27fdd88a4e4bc587f8c",
    "pak/models/parazit/arsenal/bazooka_m1_stand.md3": "09b7385ea073bc8cbb618877488480c42f893fa030ca1b743b2d764caf66e444",
    "pak/models/parazit/arsenal/bazooka_m1_projectile.md3": "412ecc077678b09bfaf8c60b179a8a67b31cca39cd0c75ea18314b0d9d6ede5e",
    "pak/models/parazit/arsenal/nq_bazooka_body.jpg": "7c2e55255f4bb4d01c80a0e86507cc3a1d0ebd5dd184970a8c0f99074bc19057",
    "pak/models/parazit/arsenal/nq_bazooka_tube.jpg": "e034e1910734d166e653c789bb81f5d3663b7e474349758265b4486b5b708492",
    "pak/sound/parazit/arsenal/bazooka_m1_fire.wav": "a875be4bf6e838ea17d64b2264e4b0bc77395572d055f70dbef3921e06be6086",
    "pak/sound/parazit/arsenal/bazooka_m1_far.wav": "69414f39d6b0bee879d3374f76f99e643a2d945ee6d69fdc1acf85fc0f65b068",
}


def asset_bytes(path):
    if path.suffix in {".cfg", ".shader", ".weap"}:
        return path.read_text(encoding="ascii").encode("ascii")
    return path.read_bytes()


def main():
    for path, digest in IMPORTED_ASSETS.items():
        if hashlib.sha256(asset_bytes(ROOT / path)).hexdigest() != digest:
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
                if asset_bytes(ROOT / asset) != asset_bytes(generated / asset):
                    raise SystemExit(f"{asset} is stale; run build-tools/{generator}")
    print(f"Verified {sum(map(len, ASSETS.values()))} generated combat assets")


if __name__ == "__main__":
    main()
