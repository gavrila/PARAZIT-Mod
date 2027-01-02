#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
"""Linux-only test of the actual bridge loader against synthetic exported tables."""
from pathlib import Path
import os
import platform
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
CXX = os.environ.get("CXX", "g++")
SUFFIX = {"x86_64": ".x86_64", "aarch64": ".aarch64"}.get(platform.machine(), "")
FLAGS = ["-std=c++17", "-g", "-O1", "-fsanitize=address,undefined",
         "-fno-omit-frame-pointer"]


def run(cmd):
    subprocess.run(cmd, check=True, cwd=ROOT)


@unittest.skipUnless(platform.system() == "Linux", "Requires Linux shared-object loader and GCC sanitizers")
class OmniBotBridgeRuntimeTest(unittest.TestCase):
    def test_synthetic_libraries(self):
        with tempfile.TemporaryDirectory() as work:
            work = Path(work)
            for name, macro in (("mock_good", []), ("mock_incomplete", ["-DPRZ_INCOMPLETE"]),
                                ("mock_noexport", ["-DPRZ_NO_EXPORT"])):
                run([CXX, *FLAGS, "-shared", "-fPIC", *macro,
                     "tests/parazit_omnibot_bridge_fixture.cpp", "-o",
                     str(work / (name + SUFFIX + ".so"))])
            exe = work / "bridge-test"
            run([CXX, *FLAGS, "-DGAMEDLL", "tests/parazit_omnibot_bridge_test.cpp",
                 "src/omnibot/common/BotLoadLibrary.cpp", "-ldl", "-o", str(exe)])
            run([str(exe), str(work)])


if __name__ == "__main__":
    unittest.main()
