"""Fetch a pinned engine checkout and a release Streamline SDK on Windows."""
from pathlib import Path
import hashlib
import subprocess
from zipfile import ZipFile

BUILD = Path(__file__).resolve().parents[1] / 'build'
COMMIT = '49a825dc52c0f1892ff5ce5cdbbe7572c638d41a'


def valid(path, digest):
    if not path.is_file():
        return False
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest() == digest


def fetch(name, url, expected):
    path = BUILD / name
    if not valid(path, expected):
        temp = path.with_suffix('.part')
        subprocess.run(['curl.exe', '--location', '--fail', '--retry', '3',
                        '-o', str(temp), url], check=True)
        if not valid(temp, expected):
            raise RuntimeError(f'SHA-256 mismatch for {name}')
        temp.replace(path)
    return path


if __name__ == '__main__':
    BUILD.mkdir(exist_ok=True)
    archive = fetch('nvidia.zip', f'https://codeload.github.com/NVIDIA-RTX/godot/zip/{COMMIT}',
                    '957c8c1090944a3a89ff0f9eb54001724e0cef7e40618ea377465520e0bf1ef2')
    fetch('sl.zip', 'https://github.com/NVIDIA-RTX/Streamline/releases/download/v2.10.0/streamline-sdk-v2.10.0.zip',
          'b0cc810c86b0335d4fd76a02d35fff53e528d2fb66c29860565130f76c9383b0')
    checkout = BUILD / ('godot-' + COMMIT)
    if not (checkout / 'SConstruct').is_file():
        with ZipFile(archive) as src:
            src.extractall(BUILD)
