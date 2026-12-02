import json
import platform
import re
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent
# __PROJECT__: the name typed in the setup (my-game)
# __TITLE__:   the same name, readable (My Game), for window and app titles
# __APPID__:   the Android application id (com.example.mygame)
FILES_WITH_PLACEHOLDER = [
    "CMakeLists.txt",
    ".vscode/launch.json",
    "README.md",
    "web/shell.html",
    "src/include/config.h",
    "resources/ui/menu.rml",
    "android/settings.gradle",
    "android/app/build.gradle",
    "android/app/src/main/AndroidManifest.xml",
]
FILES_PER_SYSTEM = [".vscode/c_cpp_properties.json", ".vscode/launch.json"]

# files that a layer appends to the project instead of copying
PARTS = {
    "README.part.md": ("README.md", "\n"),
    ".gitignore.part": (".gitignore", ""),
}

KIND_SIMPLE = 0
KIND_WINDOW = 1
KIND_GAME = 2

REQUIRED_TOOLS = ["cmake", "ninja", "clang++"]

PROJECT_README = """# {name}

## Commands

{commands}
"""

CMAKE_COMMANDS = """```
cmake --preset {preset}                          configure (once)
cmake --build --preset {preset}                  build
cmake --build --preset {preset} --target run     run
cmake --build --preset {preset} --target clean   clean
```

Presets are named after the system: `windows-debug`, `windows-release`,
`linux-debug` and `linux-release`. Use `windows-*` on Windows.
"""


def ask_name(base_folder):
    while True:
        name = input(f"Project name (will be created in {base_folder}): ").strip()
        if re.fullmatch(r"[A-Za-z0-9_-]+", name):
            return name
        print("Use only letters, numbers, - and _ (no spaces).")


def ask_choice(question, options):
    print(question)
    for i, option in enumerate(options, start=1):
        print(f"  {i}) {option}")
    while True:
        answer = input("> ").strip()
        if answer.isdigit() and 1 <= int(answer) <= len(options):
            return int(answer) - 1
        print("Type the number of one of the options.")


def ask_yes_no(question):
    while True:
        answer = input(f"{question} (y/n): ").strip().lower()
        if answer in ("y", "n"):
            return answer == "y"


def check_tools():
    missing = [t for t in REQUIRED_TOOLS if shutil.which(t) is None]
    if missing:
        print(f"Not found in PATH: {', '.join(missing)}")
        print("See the README.md in the cpp-project-generator folder for install commands.")


def copy_layer(layer, destination):
    shutil.copytree(
        ROOT / layer,
        destination,
        dirs_exist_ok=True,
        ignore=shutil.ignore_patterns("*.part*"),
    )


def project_title(name):
    words = name.replace("-", " ").replace("_", " ").split()
    return " ".join(word[:1].upper() + word[1:] for word in words) or name


def android_app_id(name):
    part = re.sub(r"[^a-z0-9]", "", name.lower())
    if not part or part[0].isdigit():
        part = "app" + part
    return "com.example." + part


def replace_placeholder(destination, name):
    values = {
        "__PROJECT__": name,
        "__TITLE__": project_title(name),
        "__APPID__": android_app_id(name),
    }
    for relative_path in FILES_WITH_PLACEHOLDER:
        path = destination / relative_path
        if not path.exists():  # optional layers (Android, RmlUi) may be absent
            continue
        with open(path, "r", encoding="utf-8", newline="") as f:
            text = f.read()
        for placeholder, value in values.items():
            text = text.replace(placeholder, value)
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write(text)


def keep_current_system_only(destination):
    label = "Windows" if platform.system() == "Windows" else "Linux"
    for relative_path in FILES_PER_SYSTEM:
        path = destination / relative_path
        with open(path, "r", encoding="utf-8") as f:
            data = json.load(f)
        data["configurations"] = [
            c for c in data["configurations"] if label in c["name"]
        ]
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            json.dump(data, f, indent="\t")
            f.write("\n")


def add_web(destination):
    (destination / "web").mkdir(exist_ok=True)
    for file in ("shell.html", "web.cmake"):
        shutil.copy(ROOT / "web" / file, destination / "web" / file)
    snippet_path = ROOT / "web" / "web-presets.json"
    presets_path = destination / "CMakePresets.json"
    with open(snippet_path, "r", encoding="utf-8") as f:
        snippet = json.load(f)
    with open(presets_path, "r", encoding="utf-8") as f:
        presets = json.load(f)
    presets["configurePresets"] += snippet["configurePresets"]
    presets["buildPresets"] += snippet["buildPresets"]
    with open(presets_path, "w", encoding="utf-8", newline="\n") as f:
        json.dump(presets, f, indent="\t")
        f.write("\n")


def remove_unneeded_gitkeep(destination):
    folder = destination / "src" / "include"
    if any(item.name != ".gitkeep" for item in folder.iterdir()):
        (folder / ".gitkeep").unlink(missing_ok=True)


def append_text(path, text):
    with open(path, "a", encoding="utf-8", newline="") as f:
        f.write(text)


def append_parts(destination, layer):
    for part, (target, separator) in PARTS.items():
        path = ROOT / layer / part
        if path.exists():
            text = path.read_text(encoding="utf-8")
            append_text(destination / target, separator + text)


def write_project_readme(destination, name, use_imgui):
    preset = "windows-debug" if platform.system() == "Windows" else "linux-debug"
    commands = CMAKE_COMMANDS.format(preset=preset)
    text = PROJECT_README.format(name=name, commands=commands)
    if use_imgui:
        text += "\nDear ImGui is included (see imgui.cmake).\n"
    with open(destination / "README.md", "w", encoding="utf-8", newline="") as f:
        f.write(text.rstrip("\n") + "\n")


def first_configure(destination):
    if shutil.which("cmake") is None:
        print("cmake was not found in PATH, skipping the first configure.")
        return False
    preset = "windows-debug" if platform.system() == "Windows" else "linux-debug"
    result = subprocess.run(["cmake", "--preset", preset], cwd=destination)
    return result.returncode == 0


def init_git(destination):
    if shutil.which("git") is None:
        print("git was not found in PATH, skipping git init.")
        return
    subprocess.run(["git", "init", "-q"], cwd=destination)
    subprocess.run(["git", "add", "."], cwd=destination)
    result = subprocess.run(
        ["git", "commit", "-q", "-m", "Initial commit"],
        cwd=destination)
    if result.returncode != 0:
        print("Commit failed. Set user.name and user.email in git, then commit.")


def print_next_steps(destination, configured):
    preset = "windows-debug" if platform.system() == "Windows" else "linux-debug"
    print(f'\nDone! Project created at "{destination}".\n')
    print("Next steps:")
    print(f"  cd {destination.name}")
    if not configured:
        print(f"  cmake --preset {preset}")
    print(f"  cmake --build --preset {preset}")
    print(f"  cmake --build --preset {preset} --target run")


def main():
    base_folder = Path.cwd()
    if base_folder == ROOT:
        base_folder = ROOT.parent
    name = ask_name(base_folder)
    kind = ask_choice(
        "Type:",
        ["simple", "window (raylib)", "game (raylib)"],
    )
    check_tools()

    destination = base_folder / name

    if destination.exists():
        print(f'The folder "{destination}" already exists.')
        return

    use_imgui = False
    if kind == KIND_WINDOW:
        use_imgui = ask_yes_no("Include Dear ImGui?")

    use_rmlui = False
    use_android = False
    if kind == KIND_GAME:
        use_rmlui = ask_yes_no("Include RmlUi (HTML/CSS user interface)?")
        if use_rmlui:
            print("RmlUi needs the FreeType development package (see the README).")
        use_android = ask_yes_no("Include Android (Gradle + CMake)?")

    copy_layer("base", destination)
    if kind != KIND_SIMPLE:
        copy_layer("raylib", destination)
    if kind == KIND_WINDOW:
        copy_layer("window", destination)
    if kind == KIND_GAME:
        copy_layer("game", destination)
        if use_rmlui:
            copy_layer("rmlui", destination)
        if use_android:
            copy_layer("android", destination)
    if use_imgui:
        copy_layer("imgui", destination)
    if kind != KIND_SIMPLE:
        add_web(destination)
    remove_unneeded_gitkeep(destination)
    replace_placeholder(destination, name)
    keep_current_system_only(destination)
    if kind != KIND_GAME:  # the game template ships its own README.md
        write_project_readme(destination, name, use_imgui)
    if kind == KIND_WINDOW:
        append_parts(destination, "window")
    if kind != KIND_SIMPLE:
        append_parts(destination, "web")
    if use_android:
        append_parts(destination, "android")
    if use_rmlui:
        append_parts(destination, "rmlui")

    configured = False
    if ask_yes_no("Run first configure now?"):
        configured = first_configure(destination)

    if ask_yes_no("Initialize a git repository?"):
        init_git(destination)

    print_next_steps(destination, configured)


if __name__ == "__main__":
    main()
