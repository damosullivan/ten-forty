"""Generate the 25x25 launcher menu icon: the dial in miniature.

A ring, a minute hand at ten-forty-five, a tip window and a centre window.
There is no room for digits at launcher size, so both windows are solid dots.
Opaque white tile, same reason as the other faces: the launcher highlights rows
in different colours on different platforms.
"""
import math
import os

from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "resources/images/menu-icon.png")
SIZE = 25
SS = 4

W = SIZE * SS


def px(v):
    return int(round(v * SS))


def polar(cx, cy, r, deg):
    a = math.radians(deg)
    return cx + r * math.sin(a), cy - r * math.cos(a)


def main():
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    image = Image.new("RGBA", (W, W), (255, 255, 255, 255))
    draw = ImageDraw.Draw(image)
    black = (0, 0, 0, 255)

    cx = cy = SIZE / 2
    r = 10.2

    draw.ellipse([px(cx - r), px(cy - r), px(cx + r), px(cy + r)],
                 outline=black, width=SS)

    # Hand at 45 minutes, tip window at the end, hub on top.
    angle = 270  # 9 o'clock
    tx, ty = polar(cx, cy, 7.0, angle)
    draw.line([px(cx), px(cy), px(tx), px(ty)], fill=black, width=SS)

    for x, y, rad in ((tx, ty, 2.8), (cx, cy, 2.8)):
        draw.ellipse([px(x - rad), px(y - rad), px(x + rad), px(y + rad)],
                     fill=black)

    icon = image.resize((SIZE, SIZE), Image.LANCZOS)
    icon = icon.point(lambda v: 255 if v >= 128 else 0).convert("RGBA")
    white = Image.new("RGBA", (SIZE, SIZE), (255, 255, 255, 255))
    white.paste(icon, (0, 0), icon)
    white.save(OUT)
    print("%s  %dx%d" % (OUT, SIZE, SIZE))


if __name__ == "__main__":
    main()
