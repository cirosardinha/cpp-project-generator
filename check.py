"""Generates every combination of the project types and checks the result.

Usage: python check.py
It does not compile anything. It checks the files, the placeholders and the
presets.
"""

import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent

BASE = ["CMakeLists.txt", "CMakePresets.json", "README.md", "src/main.cpp",
        ".clang-format"]
WEB = ["libs.cmake", "raylib.cmake", "web/shell.html", "web/web.cmake"]

# name, answers to the setup questions (after the name), files that must
# exist, files that must not exist
COMBINATIONS = [
    ("simple", "1\nn\nn\n", BASE, ["libs.cmake", "raylib.cmake", "web"]),
    ("window", "2\nn\nn\nn\n", BASE + WEB, ["imgui.cmake"]),
    ("window-imgui", "2\ny\nn\nn\n", BASE + WEB + ["imgui.cmake"], []),
    ("game", "3\nn\nn\nn\nn\n", BASE + WEB + ["src/Game.cpp", "resources"],
     ["rmlui.cmake", "android"]),
    ("game-rmlui", "3\ny\nn\nn\nn\n",
     BASE + WEB + ["src/Ui.cpp", "rmlui.cmake"], ["android"]),
    ("game-android", "3\nn\ny\nn\nn\n",
     BASE + WEB + ["android/app/build.gradle"], ["rmlui.cmake", "src/Ui.cpp"]),
    ("game-all", "3\ny\ny\nn\nn\n",
     BASE + WEB + ["src/Ui.cpp", "rmlui.cmake", "android/app/build.gradle"],
     []),
]

# a file of the project and the README section that goes with it
SECTIONS = {
    "web/web.cmake": "## Web",
    "android/app/build.gradle": "## Android",
    "rmlui.cmake": "## RmlUi",
}

LEFTOVER = re.compile(r"__(PROJECT|TITLE|APPID)__")


def check(name, answers, present, absent, folder):
    problems = []
    setup = subprocess.run(
        [sys.executable, str(ROOT / "setup.py")],
        input=f"{name}\n{answers}", cwd=folder, text=True, capture_output=True)
    if setup.returncode != 0:
        error = setup.stderr.strip().splitlines()[-1]
        return [f"setup.py failed: {error}"]

    project = folder / name
    for path in present:
        if not (project / path).exists():
            problems.append(f"missing: {path}")
    for path in absent:
        if (project / path).exists():
            problems.append(f"should not exist: {path}")
    readme = (project / "README.md").read_text(encoding="utf-8")
    for path, section in SECTIONS.items():
        if (path in present) != (section in readme):
            problems.append(f"README and {path} do not match ({section})")
    for path in project.rglob("*"):
        if ".part" in path.name:
            problems.append(f"layer part copied: {path.relative_to(project)}")
        if path.is_file() and LEFTOVER.search(
                path.read_text(encoding="utf-8", errors="ignore")):
            problems.append(f"placeholder left in {path.relative_to(project)}")

    if shutil.which("cmake"):
        result = subprocess.run(["cmake", "--list-presets"], cwd=project,
                                text=True, capture_output=True)
        has_web = "web-release" in result.stdout
        if result.returncode != 0:
            problems.append("cmake --list-presets failed")
        elif has_web != ("web/shell.html" in present):
            problems.append("web presets do not match the project type")
    return problems


failed = False
for name, answers, present, absent in COMBINATIONS:
    with tempfile.TemporaryDirectory() as folder:
        problems = check(name, answers, present, absent, Path(folder))
    print(("FAIL " if problems else "ok   ") + name)
    for problem in problems:
        print("     " + problem)
    failed = failed or bool(problems)
sys.exit(1 if failed else 0)
