#!/usr/bin/env python3
"""Motion GIFs for the README: sequential haul + camera-move clips + overhead mix."""

from __future__ import annotations

import math
from pathlib import Path

from PIL import Image, ImageDraw, ImageEnhance, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[1]
PHOTO = ROOT / "hardware" / "photos"
OUT = ROOT / "media" / "gifs"
W, H = 640, 360
DURATION = 100


def font(size: int, bold: bool = False) -> ImageFont.ImageFont:
    for path in (
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf" if bold else "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Helvetica.ttc",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    ):
        try:
            return ImageFont.truetype(path, size)
        except OSError:
            continue
    return ImageFont.load_default()


def fit(im: Image.Image) -> Image.Image:
    im = im.convert("RGB")
    src_w, src_h = im.size
    scale = max(W / src_w, H / src_h)
    nw, nh = int(src_w * scale), int(src_h * scale)
    im = im.resize((nw, nh), Image.Resampling.LANCZOS)
    left = (nw - W) // 2
    top = (nh - H) // 2
    return im.crop((left, top, left + W, top + H))


def ken_burns(src: Path, frames: int, zoom0: float, zoom1: float, x0: float, y0: float, x1: float, y1: float) -> list[Image.Image]:
    base = Image.open(src).convert("RGB")
    base = ImageEnhance.Contrast(base).enhance(1.05)
    bw, bh = base.size
    out: list[Image.Image] = []
    for i in range(frames):
        t = i / (frames - 1)
        t = t * t * (3 - 2 * t)
        z = zoom0 + (zoom1 - zoom0) * t
        cw, ch = bw / z, bh / z
        max_x = bw - cw
        max_y = bh - ch
        left = (x0 + (x1 - x0) * t) * max_x
        top = (y0 + (y1 - y0) * t) * max_y
        left = max(0.0, min(left, max_x))
        top = max(0.0, min(top, max_y))
        crop = base.crop((int(left), int(top), int(left + cw), int(top + ch)))
        frame = crop.resize((W, H), Image.Resampling.LANCZOS)
        smear = frame.filter(ImageFilter.GaussianBlur(0.45))
        frame = Image.blend(frame, smear, 0.10)
        out.append(frame)
    return out


def interpolate_seq(paths: list[Path], between: int = 5) -> list[Image.Image]:
    stills = [fit(Image.open(p)) for p in paths]
    frames: list[Image.Image] = []
    for i, a in enumerate(stills):
        b = stills[(i + 1) % len(stills)]
        frames.append(a)
        for k in range(1, between + 1):
            t = k / (between + 1)
            frames.append(Image.blend(a, b, t))
    return frames


def save_gif(frames: list[Image.Image], dest: Path, duration: int = DURATION) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    palette = frames[0].quantize(colors=48, method=Image.Quantize.MEDIANCUT)
    indexed = [f.quantize(palette=palette) for f in frames]
    indexed[0].save(
        dest,
        save_all=True,
        append_images=indexed[1:],
        duration=duration,
        loop=0,
        optimize=True,
    )
    print(f"wrote {dest.name}  {dest.stat().st_size / 1024:.0f} KB  {len(frames)} frames")


def caption(frame: Image.Image, text: str) -> Image.Image:
    im = frame.copy()
    dr = ImageDraw.Draw(im, "RGBA")
    dr.rectangle((0, H - 36, W, H), fill=(12, 12, 14, 180))
    dr.text((12, H - 28), text, font=font(14), fill=(236, 241, 247))
    return im.convert("RGB")


def tank_mix(throttle: float, steer: float) -> tuple[float, float]:
    left = throttle + steer
    right = throttle - steer
    peak = max(abs(left), abs(right), 1e-6)
    if peak > 1:
        left /= peak
        right /= peak
    return left, right


def overhead_mix_frames() -> list[Image.Image]:
    yard = PHOTO / "14-dirt-yard-empty.jpg"
    if yard.exists():
        bg = fit(Image.open(yard))
    else:
        bg = Image.new("RGB", (W, H), (92, 74, 52))
    bg = ImageEnhance.Brightness(bg).enhance(0.92)

    n = 48
    x, y, heading = 120.0, 250.0, 0.0
    trail: list[tuple[float, float]] = []
    frames: list[Image.Image] = []
    for i in range(n):
        t = i / (n - 1)
        if t < 0.28:
            throttle, steer = 0.85, 0.0
            gesture = "PITCH FORWARD  →  haul"
        elif t < 0.50:
            throttle, steer = 0.55, 0.72
            gesture = "ROLL RIGHT  →  skid steer"
        elif t < 0.68:
            throttle, steer = 0.80, 0.0
            gesture = "PITCH FORWARD  →  haul"
        elif t < 0.86:
            throttle, steer = -0.55, 0.0
            gesture = "PITCH BACK  →  reverse"
        else:
            throttle, steer = 0.0, 0.0
            gesture = "LEVEL  →  failsafe / stop"

        left, right = tank_mix(throttle, steer)
        v = (left + right) * 0.5 * 7.2
        yaw = (right - left) * 0.18
        heading += yaw
        x += math.cos(heading) * v
        y += math.sin(heading) * v
        x = max(70, min(W - 70, x))
        y = max(80, min(H - 50, y))
        trail.append((x, y))

        frame = bg.copy()
        dr = ImageDraw.Draw(frame)
        if len(trail) > 1:
            dr.line(trail, fill=(40, 32, 24), width=7)
        # truck body
        ca, sa = math.cos(heading), math.sin(heading)

        def rot(px: float, py: float) -> tuple[int, int]:
            return int(x + px * ca - py * sa), int(y + px * sa + py * ca)

        body = [rot(-28, -16), rot(32, -16), rot(32, 16), rot(-28, 16)]
        dr.polygon(body, fill=(28, 30, 32), outline=(232, 120, 48))
        deck = [rot(4, -12), rot(28, -12), rot(28, 12), rot(4, 12)]
        dr.polygon(deck, fill=(70, 74, 78))
        dr.ellipse([rot(10, -6)[0] - 6, rot(10, -6)[1] - 6, rot(10, 6)[0] + 6, rot(10, 6)[1] + 6], fill=(48, 48, 52))
        for wx, wy in ((-18, -18), (-18, 18), (18, -18), (18, 18)):
            cx, cy = rot(wx, wy)
            dr.ellipse((cx - 8, cy - 8, cx + 8, cy + 8), fill=(22, 22, 24), outline=(60, 60, 62))
        dr.rectangle((0, 0, W, 44), fill=(16, 16, 18))
        dr.text((12, 8), "FIRMWARE MIX  left=T+S  right=T−S   50 Hz packets", font=font(13, True), fill=(236, 241, 247))
        dr.text((12, 26), gesture, font=font(13), fill=(232, 168, 72))
        bar_y = H - 28
        dr.rectangle((0, H - 40, W, H), fill=(16, 16, 18))
        dr.rectangle((40, bar_y - 8, 40 + int(110 * abs(left)), bar_y + 8), fill=(80, 180, 120) if left >= 0 else (196, 72, 72))
        dr.rectangle((400, bar_y - 8, 400 + int(110 * abs(right)), bar_y + 8), fill=(80, 180, 120) if right >= 0 else (196, 72, 72))
        dr.text((12, bar_y - 8), "L", font=font(14, True), fill=(200, 200, 200))
        dr.text((372, bar_y - 8), "R", font=font(14, True), fill=(200, 200, 200))
        frames.append(frame)
    return frames


def glove_split_frames() -> list[Image.Image]:
    glove_path = PHOTO / "04-glove-controller.jpg"
    truck_seq = [PHOTO / f"seq-drive-0{i}.jpg" for i in range(1, 5)]
    if not glove_path.exists() or not all(p.exists() for p in truck_seq):
        src = PHOTO / "13-glove-commands-forward.jpg"
        return [caption(f, "glove pitch  →  truck forward") for f in ken_burns(src, 24, 1.05, 1.18, 0.2, 0.35, 0.55, 0.45)]

    glove = fit(Image.open(glove_path))
    trucks = interpolate_seq(truck_seq, between=2)
    frames: list[Image.Image] = []
    n = len(trucks)
    for i, truck in enumerate(trucks):
        t = i / max(n - 1, 1)
        g = glove.copy()
        # fake tilt: rotate glove slightly as the haul progresses then back
        angle = math.sin(t * math.pi) * 12
        g = g.rotate(angle, resample=Image.Resampling.BICUBIC, fillcolor=(20, 18, 16))
        g = g.resize((W // 2, H), Image.Resampling.LANCZOS)
        tr = truck.resize((W // 2, H), Image.Resampling.LANCZOS)
        canvas = Image.new("RGB", (W, H))
        canvas.paste(g, (0, 0))
        canvas.paste(tr, (W // 2, 0))
        dr = ImageDraw.Draw(canvas)
        dr.line((W // 2, 0, W // 2, H), fill=(232, 120, 48), width=3)
        dr.rectangle((0, 0, W, 28), fill=(16, 16, 18))
        dr.text((10, 6), "GLOVE  pitch / roll", font=font(13, True), fill=(236, 241, 247))
        dr.text((W // 2 + 10, 6), "TRUCK  4WD mix  ·  5 lb deck", font=font(13, True), fill=(236, 241, 247))
        frames.append(canvas)
    return frames


def main() -> None:
    seq = [PHOTO / f"seq-drive-0{i}.jpg" for i in range(1, 5)]
    if all(p.exists() for p in seq):
        haul = interpolate_seq(seq, between=3)
        haul = [caption(f, "realtime haul  ·  5 lb payload  ·  4WD 12.8 V LFP") for f in haul]
        save_gif(haul, OUT / "01-realtime-haul.gif", duration=90)

    turn = PHOTO / "11-turning-dirt.jpg"
    if turn.exists():
        frames = ken_burns(turn, 20, 1.06, 1.22, 0.15, 0.40, 0.70, 0.45)
        frames = [caption(f, "skid steer  ·  left = T+S  ·  right = T−S") for f in frames]
        save_gif(frames, OUT / "02-skid-turn.gif")

    split = glove_split_frames()
    save_gif(split, OUT / "03-glove-to-truck.gif", duration=85)

    ramp = PHOTO / "15-ramp-climb.jpg"
    if ramp.exists():
        frames = ken_burns(ramp, 18, 1.04, 1.20, 0.25, 0.55, 0.55, 0.30)
        frames = [caption(f, "ramp climb  ·  5 lb strapped on deck") for f in frames]
        save_gif(frames, OUT / "04-ramp-climb.gif")

    save_gif(overhead_mix_frames(), OUT / "05-overhead-mix.gif", duration=95)

    incoming = PHOTO / "12-coming-at-camera.jpg"
    if incoming.exists():
        frames = ken_burns(incoming, 18, 1.02, 1.28, 0.45, 0.40, 0.50, 0.48)
        frames = [caption(f, "coming at camera  ·  knobby 4WD") for f in frames]
        save_gif(frames, OUT / "06-coming-at-camera.gif")


if __name__ == "__main__":
    main()
