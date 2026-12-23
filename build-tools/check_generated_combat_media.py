"""Validate the checked-in, reproducible combat media without modifying the checkout."""

from pathlib import Path
import hashlib
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]

HD_TEXTURES = {
    "pak/models/parazit/charges/bomb_metal.tga": "19c2fa7f85336e7e2b51fa455db3f1a2ce29a87823bc59dce075934224a25380",
    "pak/models/parazit/sandbags/sandbags.tga": "dc1b9ff1a50e83c6277ca6eb717f8b0983144237184a73f772c1b40a73a0fb17",
}

ASSETS = {
    "generate_charge_variants.py": tuple(
        f"pak/models/parazit/charges/{name}.{extension}"
        for name in ("canvas", "waxed")
        for extension in ("md3", "tga")
    ) + (
        "pak/models/parazit/charges/bomb_world.md3",
        "pak/models/parazit/charges/bomb_held.md3",
        "pak/models/parazit/charges/bomb_pickup.md3",
        "pak/models/parazit/charges/bomb_metal.tga",
        "pak/models/parazit/charges/molotov_wick.md3",
        "pak/models/parazit/charges/molotov_wick.tga",
        "pak/models/parazit/charges/molotov_smoke.tga",
        "pak/icons/parazit_bomb.tga",
    ),
    "generate_tracer_hd.py": (
        "pak/gfx/parazit/tracer_hd.tga",
        "pak/scripts/parazit_tracers.shader",
    ),
    "generate_sandbags.py": (
        "pak/models/parazit/sandbags/sandbags.md3",
        "pak/models/parazit/sandbags/sandbags.tga",
        "pak/scripts/parazit_sandbags.shader",
    ),
    "generate_explosion_audio.py": (
        "pak/sound/parazit/explosion_tail.wav",
    ),
    "generate_shellshock_audio.py": (
        "pak/sound/parazit/shellshock_ring.wav",
    ),
    "generate_parazit_announcer.py": (
        "pak/sound/parazit/announcer_ready.wav",
    ),
}

RESTRICTED_ASSETS = {
    "history/06a3fd6/pak/weapons/bazooka_m1.weap": "0af04ef2ff16081d812aa24ebb5e2030a750280479d8dc1b089cbc075ac6c142",
    "history/49f9736/pak/weapons/bazooka_m1.weap": "4d9dff186e1ea81e32ce818bbbe2123a3fbd48526b65e4453b69faa177bd394a",
    "pak/gfx/limbo/weaponcard03.tga": "652f2400fbf00c821ae229366ab605027ec2627390c3ed9127fd888ce5129a5a",
    "pak/models/ammo/bazooka.md3": "e66e86f766b4a73cc09cb58861835945640b4de18d3201f148e986fa4c6ada35",
    "pak/models/ammo/panzerfaust.md3": "35294af7e28c97ded5f95ecbf131afb5a9b25062ac90207b12ee51e887947ae9",
    "pak/models/parazit/arsenal/bar/anim.cfg": "ebea6b2081905aa3b8fb89422afe0ad5db8066e1869bc01e13127543b3efcfa6",
    "pak/models/parazit/arsenal/bar/bar3rd.md3": "708183bea710b14eff27bd0ec3b08fc1f8465839889c734ec3a725345286ab94",
    "pak/models/parazit/arsenal/bar/bar_pickup.md3": "27e9904561920959bdea7578bb6102af6797d2a8b9c0820b885455dd6409ee33",
    "pak/models/parazit/arsenal/bar/barbarrel.jpg": "390e9fd5f53e11d9ae3ebd86d1fa806cb3956a00e1cd04254be5f2783519753c",
    "pak/models/parazit/arsenal/bar/barclipbolt.jpg": "8ed06cfd592a4c92369c9ba1044b8f1730253f38c5c0b82a139541cb02911c54",
    "pak/models/parazit/arsenal/bar/barmisc.jpg": "f2f3a5b7ae929c6427d18a3ad20a27133a5ef209649cf96c99c048b923a0fade",
    "pak/models/parazit/arsenal/bar/barsight.jpg": "0993e73a4f73712fc7a703074bfa0185810f1a9f92b484bf09e774a548d2c2ad",
    "pak/models/parazit/arsenal/bar/barstock.jpg": "7c37bcffb3418155a985538f500081bf315395b43263dd1e423e040c2a18b126",
    "pak/models/parazit/arsenal/bar/icon.tga": "9fbb7ead49bbd9e3b3e5cc6cc41195a2fad6ec255445823eae34e9e77d200020",
    "pak/models/parazit/arsenal/bar/icon_select.tga": "ff7e0b3bc258650cf3590608a878d331032969c050494a063d70a37ac15ad24e",
    "pak/models/parazit/arsenal/bar/v_bar.md3": "45bcaf047b018925c57ff6630ccb524f75044f08ef3c46dfb286e68e870b7969",
    "pak/models/parazit/arsenal/bar/v_bar_barrel.md3": "19a4a9a80ffeb4cdaadafff74c7acab39eeadcf36ba021b5459ad76f6a611c57",
    "pak/models/parazit/arsenal/bar/v_bar_barrel2.md3": "6f469fcbe3cacabc1d594056747d920cbdb22247d2e806bdad25e549a749db90",
    "pak/models/parazit/arsenal/bar/v_bar_barrel3.md3": "c5422075147f0aec14cc03c40a615b792373a44c6c28f3df4d735c14a6520bb1",
    "pak/models/parazit/arsenal/bar/v_bar_barrel4.md3": "a85a14b41e9dd73e09f38c4c544c261c670440072702c6952779e3219aa91b67",
    "pak/models/parazit/arsenal/bar/v_bar_barrel5.md3": "334e13a1ae7e486717bba9835e32d3227e24732154b9828244ef43c5847ea4e8",
    "pak/models/parazit/arsenal/bar/v_bar_barrel6.md3": "e993a46ff733e1fd6479a26fa8a6ac04e59b27aa5002432bdd8b58432ecbd499",
    "pak/models/parazit/arsenal/bar/v_bar_hand.md3": "ffb5b67249985ec91482adce5e439172fb943dfc40e929532311b18f37efe928",
    "pak/models/parazit/arsenal/bar_card.tga": "55904d67be1310c3d26a86b87a3a235ffa8405b734c716c5c6e2560c19b846f2",
    "pak/models/parazit/arsenal/mp34/anim.cfg": "a40d8bd85e54502a217a93e8d98ea8cf75b8f8246f78d7ecf524fcbb407fb58a",
    "pak/models/parazit/arsenal/mp34/icon.tga": "d6c520863f02000b39786cc8ad1ce6cef4b2ee366f37ae3fa6a8c4d5ff789943",
    "pak/models/parazit/arsenal/mp34/icon_select.tga": "ff4c8dacdea085b28e2d166e735dcea876de9a09ad68914cf31dd06c609702d7",
    "pak/models/parazit/arsenal/mp34/mp34.tga": "7b08ea3d6cd9300617bfb9863c43df12e339cabe10d587b457b2d2fc5c8b0466",
    "pak/models/parazit/arsenal/mp34/mp34_3rd.md3": "1b6e0774fc5566403f9593e4ec4cd2c59a6a00626060fb84c2802f1b5835b36a",
    "pak/models/parazit/arsenal/mp34/mp34_pickup.md3": "534cd5bfeba2ba7b0631e21acd5923151dd4ad641d9fc18995370d3e7edf09e8",
    "pak/models/parazit/arsenal/mp34/mp34stock.jpg": "f69cb711b06a96e26222077d4f08ffa82ec1b54c9f9dea3397ac1a0388724e8e",
    "pak/models/parazit/arsenal/mp34/v_mp34.md3": "5b2523236c3a574ae95ec5c102ae19099a1407208821cddfa6902b31a135197e",
    "pak/models/parazit/arsenal/mp34/v_mp34_barrel.md3": "dc57f4a367e8dce1a5d531a9d344353d709d068e0bd4dea9e32df59cd8010173",
    "pak/models/parazit/arsenal/mp34/v_mp34_barrel2.md3": "3bfac8385dbaec2c1114032377aedd0e935682177dbb43fa8e548c80430439dd",
    "pak/models/parazit/arsenal/mp34/v_mp34_barrel3.md3": "8576d24d80e92257f201d4f264d83c5ed2990ea6a67752846aa54a504fc06841",
    "pak/models/parazit/arsenal/mp34/v_mp34_hand.md3": "c41f2fe0759e86133a561653a46853cdbd4a684a212f940d5bf62ee5eb5bba77",
    "pak/models/parazit/arsenal/mp34_card.tga": "323261d1cc6cc5404ae92ec22308ca8eb9eddd9f6859d84c7827f5d7d5f62f19",
    "pak/models/parazit/arsenal/stg44/anim.cfg": "239b200b1c3a1594eb920f49d31abb4230c4236594f6636872ca1cf485a4fa1c",
    "pak/models/parazit/arsenal/stg44/icon.tga": "97fd56d89b1ea00f8aa3dccf1a5a908da293ee5b017753c02085631c767f1c4b",
    "pak/models/parazit/arsenal/stg44/icon_select.tga": "68bbb6e93bafde4dc195989d78f083f602d7324957eb8c801a3b5a543b6f98ae",
    "pak/models/parazit/arsenal/stg44/mp44_3rd.md3": "a96280885fa1aee38cea5b3d453fc988cf1b3be2d5d6db0afa8e72d478ac5b2c",
    "pak/models/parazit/arsenal/stg44/mp44_pickup.md3": "32a900a9df37e0ebd0b514b9026a3f8585899331cd3c921b3fa66aa04d615e58",
    "pak/models/parazit/arsenal/stg44/mp44body.jpg": "09adf6701ee6e26cec37af1b6042e7e5b12d651c8a0ec5424e48a76638b18550",
    "pak/models/parazit/arsenal/stg44/mp44stock.jpg": "a771fb222babadb97df4bb2145a0e5fce5a905400eabf1bf1694471d863eb5b1",
    "pak/models/parazit/arsenal/stg44/v_mp44.md3": "72952d7613c44ed82c87ca34741ae01fbaf2335b514911c98e958393278ef82e",
    "pak/models/parazit/arsenal/stg44/v_mp44_barrel.md3": "bf8f35af17e48d73551608a278de71270ed174a5ef9aa59fbc730843507430f1",
    "pak/models/parazit/arsenal/stg44/v_mp44_barrel2.md3": "f0ac85aa178a02c4dbfec4b81ee9d8ff2bc0e549fb9a69c1c1c8d206ee810aaf",
    "pak/models/parazit/arsenal/stg44/v_mp44_hand.md3": "d3560e6f0de4ff388391d828f615ca60a2ef74a9aa541f4b8ec06e188c384dfd",
    "pak/models/parazit/arsenal/stg44_card.tga": "e6b5e6faf9e67c1c1213fd33c47a8c9f7f99be89ed4765c995f62f437e481cf2",
    "pak/sound/parazit/arsenal/bar_far.wav": "6e50713c9d886d6abab6623c9def7e8a6d774fd2b49f6a35b591af1df28a2048",
    "pak/sound/parazit/arsenal/bar_fire.wav": "e0caf311e31a0544d51b7e3f88061135f56b1521613e74f819f96013aa0755fd",
    "pak/sound/parazit/arsenal/bar_reload.wav": "787f715bfca037b5a3fcd6f13a3cb82f871e29ea2049ef98ab63d7131c087b8d",
    "pak/sound/parazit/arsenal/bar_reload_fast.wav": "f83b3e46d0fc599f678bf1a6db8bb301e9f052e3008f3137c9b2224fb38e173a",
    "pak/sound/parazit/arsenal/mp34_fire.wav": "69d9340c67cd3f6978fc1f8077414563e8480ef59881cb00c1b63b415c20f19f",
    "pak/sound/parazit/arsenal/stg44_far.wav": "8698ba2cb3854f6faadc544a3616d8e4e34c2ed12ddf45685ad88ac70897edd6",
    "pak/sound/parazit/arsenal/stg44_fire.wav": "3111cc4e09966462f9ea28532909fd628dc28409eb6a8fe966bb26d58c9fe214",
    "pak/weapons/bar.weap": "650ff3a66020c2467463d035b308e35464f9658b3dfb35b0e5abf28ef88831bc",
    "pak/weapons/mp34.weap": "ca7e00f2bbd75320a9ad559c143731793b685769c83a47d1133538288ea25989",
    "pak/weapons/stg44.weap": "b290d3d5d733b27a229711a4f56c0593437f89872c31471adfa4bec2e5bbfaab",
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
    restricted_hashes = set(RESTRICTED_ASSETS.values())
    for path in (ROOT / "pak").rglob("*"):
        if path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() in restricted_hashes:
            raise SystemExit(f"Uncleared NoQuarter media remains in the source package tree: {path.relative_to(ROOT)}")

    with tempfile.TemporaryDirectory(prefix="parazit-media-") as directory:
        generated = Path(directory)
        tools = generated / "build-tools"
        tools.mkdir()
        for generator in ASSETS:
            shutil.copyfile(ROOT / "build-tools" / generator, tools / generator)
        shutil.copyfile(ROOT / "build-tools/generate_charge_variants.py",
                        tools / "generate_charge_variants.py")
        for generator, assets in ASSETS.items():
            for asset in assets:
                (generated / asset).parent.mkdir(parents=True, exist_ok=True)
            subprocess.run([sys.executable, str(tools / generator)], check=True)
            for asset in assets:
                if asset in HD_TEXTURES:
                    if hashlib.sha256((ROOT / asset).read_bytes()).hexdigest() != HD_TEXTURES[asset]:
                        raise SystemExit(f"Unexpected HD texture: {asset}")
                    continue
                if asset_bytes(ROOT / asset) != asset_bytes(generated / asset):
                    raise SystemExit(f"{asset} is stale; run build-tools/{generator}")
    print(f"Verified {sum(map(len, ASSETS.values()))} generated combat assets")


if __name__ == "__main__":
    main()
