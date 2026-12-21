"""Fetch pinned, project-local Godot tools for Windows x64. Requires Python 3.11+."""
import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
from zipfile import ZipFile

TOOLS = Path(__file__).resolve().parent / ".tools"
RELEASE = "https://github.com/godotengine/godot/releases/download/4.8-stable/"
BINDINGS = "https://codeload.github.com/godotengine/godot-cpp/zip/refs/tags/10.0.1-stable"


def matches(path, expected):
    if not path.is_file():
        return False
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest() == expected


def fetch(name, url, expected):
    path = TOOLS / name
    if not matches(path, expected):
        temporary = path.with_suffix(".part")
        subprocess.run(["curl.exe", "--fail", "--location", "--retry", "2",
                        "--output", str(temporary), url], check=True)
        if not matches(temporary, expected):
            raise RuntimeError(f"SHA-256 mismatch for {name}")
        temporary.replace(path)
    return path


def main():
    TOOLS.mkdir(exist_ok=True)
    editor = {
        "Godot_v4.8-stable_win64.exe": "8c7728414c31641c0ce9411dc0e00f2f06915890d7fbf94e63b6592379ee491c",
        "Godot_v4.8-stable_win64_console.exe": "ed6b4ff9746751385a42427bc2000307002a220d3672a9aed9c0fea44669527e",
    }
    if not all(matches(TOOLS / name, sha) for name, sha in editor.items()):
        name = "Godot_v4.8-stable_win64.exe.zip"
        archive = fetch(name, RELEASE + name, "a7e86c1dcbf8a1846f5f26c3d35a2bdd222459b5fc74c52f13f4422941e38001")
        with ZipFile(archive) as package:
            for exe in editor:
                package.extract(exe, TOOLS)

    template = TOOLS / "windows_release_x86_64.exe"
    if not matches(template, "582330ed96d4981bc408e6db5cf2c46033c5e46c43254f229a6ab1ee1711f9eb"):
        name = "Godot_v4.8-stable_export_templates.tpz"
        archive = fetch(name, RELEASE + name, "b8469c093e25fab3b78c8e3e12474cd962550116ba363eac7bb83adc9c730c78")
        with ZipFile(archive) as package, package.open("templates/" + template.name) as src, template.open("wb") as dst:
            shutil.copyfileobj(src, dst)
        # Keep only the Windows release template from the multi-platform package.
        archive.unlink()

    if not (TOOLS / "godot-cpp-10.0.1-stable" / "SConstruct").exists():
        archive = fetch("godot-cpp.zip", BINDINGS, "4f35a8e29276de2235c877f1963bf22286b33f920acc847d405d7d1f7a781ab4")
        with ZipFile(archive) as package:
            package.extractall(TOOLS)
    if not (TOOLS / "scons" / "scons-4.10.1.dist-info" / "METADATA").exists():
        subprocess.run([sys.executable, "-m", "pip", "install", "--disable-pip-version-check",
                        "--only-binary=:all:", "--no-deps", "--target", str(TOOLS / "scons"),
                        "SCons==4.10.1"], check=True)


if __name__ == "__main__":
    main()
