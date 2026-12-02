"""Generate the 25x25 launcher icon: a big hour with a small quarter-pie.

At launcher size there is no room for a written fraction, so the icon uses the
face's other motif: the ringed pie. Opaque white tile, same reason as the other
faces: the launcher highlights rows in different colours on different
platforms.
"""
import math
import os

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "resources/images/menu-icon.png")
FONT = os.path.join(
    os.path.expanduser("~"),
    ".local/share/pebble-sdk/SDKs/4.44/toolchain/moddable/"
    "contributed/conversationalAI/fonts/Roboto-Bold.ttf",
)
SIZE = 25
SS = 8
W = SIZE * SS


def px(v):
    return int(round(v * SS))


def main():
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    image = Image.new("RGBA", (W, W), (255, 255, 255, 255))
    draw = ImageDraw.Draw(image)
    black = (0, 0, 0, 255)

    # The hour, slightly above centre.
    font = ImageFont.truetype(FONT, 17 * SS)
    text = "3"
    b = draw.textbbox((0, 0), text, font=font)
    tw, th = b[2] - b[0], b[3] - b[1]
    cx = W / 2
    draw.text((cx - tw / 2 - b[0], 8 * SS - th / 2 - b[1]), text, font=font,
              fill=black)

    # A quarter-pie below it.
    d = 7 * SS
    r = d / 2
    pcx, pcy = cx, 19.5 * SS
    box = [pcx - r, pcy - r, pcx + r, pcy + r]
    ring = max(1, SS)
    draw.pieslice(box, start=270, end=360, fill=black)
    draw.ellipse(box, outline=black, width=ring)

    icon = image.resize((SIZE, SIZE), Image.LANCZOS)
    icon = icon.point(lambda v: 255 if v >= 128 else 0).convert("RGBA")
    white = Image.new("RGBA", (SIZE, SIZE), (255, 255, 255, 255))
    white.paste(icon, (0, 0), icon)
    white.save(OUT)
    print("%s  %dx%d" % (OUT, SIZE, SIZE))


if __name__ == "__main__":
    main()
