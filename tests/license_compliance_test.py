# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
import hashlib
import importlib
from pathlib import Path
import sys
import tempfile
import tarfile
import io
import zipfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "build-tools"))
from distribution_licenses import stage_notices, NOTICES, ROOT
from check_license_compliance import check, check_package_manifest, check_packages, file_sha256, verify_notices


class LicensingTests(unittest.TestCase):
    def test_policy(self):
        check()

    def test_local_notices_are_complete_and_not_certified(self):
        with tempfile.TemporaryDirectory() as d:
            paths = stage_notices(d)
            for name, path in NOTICES.items():
                self.assertEqual(paths[name].read_bytes(), (ROOT / path).read_bytes())
            self.assertIn("LOCAL DEVELOPMENT PACKAGE", paths["SOURCE-CODE.txt"].read_text())

    def test_release_manifest_checks_missing_and_corrupt_assets(self):
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d)
            asset = folder / "sample.zip"
            asset.write_bytes(b"fixture")
            manifest = folder / "SHA256SUMS.txt"
            line = hashlib.sha256(b"fixture").hexdigest() + "  sample.zip\n"
            manifest.write_text(line)
            self.assertEqual(check_package_manifest(folder, {"sample.zip"}), {"sample.zip"})
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"missing.zip"})
            asset.write_bytes(b"changed")
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"sample.zip"})
            asset.write_bytes(b"fixture")
            (folder / "extra.pk3").write_bytes(b"unexpected")
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"sample.zip"})

    def test_notice_contents_and_source_identity(self):
        sha = "a" * 40
        source = "PARAZIT-Mod-test-Source.zip"
        prefix = "docs/licenses/"
        members = {prefix + name: (ROOT / path).read_bytes() for name, path in NOTICES.items()}
        members[prefix + "SOURCE-CODE.txt"] = f"Checkout: {sha}\nSource archive: {source}\n".encode()
        verify_notices(members.__getitem__, members, prefix, sha, source)
        members[prefix + "LICENSE"] = b"unrelated license"
        with self.assertRaises(SystemExit):
            verify_notices(members.__getitem__, members, prefix, sha, source)
        members[prefix + "LICENSE"] = (ROOT / NOTICES["LICENSE"]).read_bytes()
        with self.assertRaises(SystemExit):
            verify_notices(members.__getitem__, members, prefix, "b" * 40, source)

    def test_streamed_hash_matches_whole_file(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "large"
            data = b"sample" * 400000
            path.write_bytes(data)
            self.assertEqual(file_sha256(path), hashlib.sha256(data).hexdigest())

    def test_complete_candidate_archive_inventory(self):
        from package_ci import PLATFORMS
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d)
            version = "fixture"
            prefix = "PARAZIT-Mod-" + version
            sha = "a" * 40
            source = prefix + "-Source.zip"
            with zipfile.ZipFile(folder / source, "w") as archive:
                archive.comment = sha.encode()
                for name in ("LICENSE", "LICENSES/ET-COPYING.txt", "src/game/g_main.cpp",
                             "CMakeLists.txt", "GNUmakefile", "build-tools/package_ci.py"):
                    archive.writestr("PARAZIT-Mod-source/" + name, b"fixture")
            contents = {name: (ROOT / path).read_bytes() for name, path in NOTICES.items()}
            contents["SOURCE-CODE.txt"] = f"Checkout: {sha}\nSource archive: {source}\n".encode()

            def create_zip(name, member_prefix, notices=True):
                with zipfile.ZipFile(folder / name, "w") as archive:
                    archive.writestr("fixture.txt", b"fixture")
                    if notices:
                        for member, data in contents.items():
                            archive.writestr(member_prefix + member, data)

            create_zip(f"parazit-{version}.pk3", "docs/licenses/")
            for kind in ("Full", "Server-Configs", "Documentation", "Levelshots", "Windows",
                         "Android", "WebAssembly", *("macOS" if p == "macos" else p.replace("/", "-")
                                                       for p in PLATFORMS)):
                create_zip(f"{prefix}-{kind}.zip",
                           "parazit/" if kind in ("Full", "Server-Configs") else "docs/licenses/",
                           kind not in ("Documentation", "Levelshots"))
            with tarfile.open(folder / f"{prefix}-Linux.tar.gz", "w:gz") as archive:
                for name, data in contents.items():
                    info = tarfile.TarInfo("docs/licenses/" + name)
                    info.size = len(data)
                    archive.addfile(info, io.BytesIO(data))

            def manifest():
                assets = sorted(p for p in folder.iterdir() if p.name != "SHA256SUMS.txt")
                (folder / "SHA256SUMS.txt").write_text(
                    "".join(f"{file_sha256(p)}  {p.name}\n" for p in assets))

            manifest()
            check_packages(folder, sha)
            # Even a rewritten checksum must not hide a changed copyright file.
            contents["LICENSE"] = b"unrelated"
            create_zip(f"{prefix}-Windows.zip", "docs/licenses/")
            manifest()
            with self.assertRaises(SystemExit):
                check_packages(folder, sha)

    def test_official_package_refuses_missing_source_archive(self):
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(ValueError):
                stage_notices(d, official=True)


if __name__ == "__main__":
    unittest.main()
