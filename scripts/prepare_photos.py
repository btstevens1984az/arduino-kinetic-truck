#!/usr/bin/env python3
"""Copy generated stills into hardware/photos and media/diagrams, GitHub-sized."""

from __future__ import annotations

import shutil
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
PHOTO = ROOT / "hardware" / "photos"
DIAG = ROOT / "media" / "diagrams"
SRC_CANDIDATES = [
    Path("/Users/brandonstevens/.cursor/projects/Users-brandonstevens-Cursor-Projects-arduino-kinetic-truck/assets"),
    ROOT / "assets",
    PHOTO,
]

PHOTO_NAMES = [
    "00-hero-assembled.jpg",
    "01-front-assembled.jpg",
    "02-side-profile.jpg",
    "03-overhead.jpg",
    "04-glove-controller.jpg",
    "05-chassis-motors.jpg",
    "06-battery-pack.jpg",
    "07-hauling-5lb.jpg",
    "08-wiring-bay.jpg",
    "09-frame-on-bench.jpg",
    "11-turning-dirt.jpg",
    "12-coming-at-camera.jpg",
    "13-glove-commands-forward.jpg",
    "14-dirt-yard-empty.jpg",
    "15-ramp-climb.jpg",
    "seq-drive-01.jpg",
    "seq-drive-02.jpg",
    "seq-drive-03.jpg",
    "seq-drive-04.jpg",
]


def find(name: str) -> Path | None:
    for folder in SRC_CANDIDATES:
        p = folder / name
        if p.exists():
            return p
    return None


def save_jpeg(im: Image.Image, dest: Path, max_side: int = 1600, quality: int = 82) -> None:
    im = im.convert("RGB")
    w, h = im.size
    scale = max_side / max(w, h)
    if scale < 1:
        im = im.resize((int(w * scale), int(h * scale)), Image.Resampling.LANCZOS)
    dest.parent.mkdir(parents=True, exist_ok=True)
    im.save(dest, "JPEG", quality=quality, optimize=True, progressive=True)
    print(f"  {dest.relative_to(ROOT)}  {dest.stat().st_size / 1024:.0f} KB")


def main() -> None:
    PHOTO.mkdir(parents=True, exist_ok=True)
    DIAG.mkdir(parents=True, exist_ok=True)
    logo = find("kinetic-truck-logo.jpg")
    if logo:
        save_jpeg(Image.open(logo), DIAG / "kinetic-truck-logo.jpg", max_side=900, quality=85)
    for name in PHOTO_NAMES:
        src = find(name)
        if not src:
            print("missing", name)
            continue
        save_jpeg(Image.open(src), PHOTO / name)


if __name__ == "__main__":
    main()
