"""Generate the 25x25 launcher menu icon.

The face has no dial, so the icon cannot lean on one. Two options were tried:
the two windows at ten-ten, and a single window with its number. The number
wins at 25px: two beads that small are just blobs, and a knocked-out digit is
the one thing this face has that no other face does. The tile stays opaque
white for the same reason as Ten Forty and Bauhaus: the launcher highlights
rows in different colours on different platforms.
"""
from PIL import Image, ImageDraw, ImageFont
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "resources/images/menu-icon.png")
SIZE = 25
SS = 6  # supersample, then threshold
W = SIZE * SS
FONT = "/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf"


def px(v):
    return int(round(v * SS))


def main():
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    image = Image.new("RGBA", (W, W), (255, 255, 255, 255))
    draw = ImageDraw.Draw(image)

    # One window, 19px across, centred.
    r = 10.0
    draw.ellipse([px(SIZE / 2 - r), px(SIZE / 2 - r),
                  px(SIZE / 2 + r), px(SIZE / 2 + r)], fill="black")

    text = "10"
    font = ImageFont.truetype(FONT, int(round(11 * SS)))
    box = draw.textbbox((0, 0), text, font=font)
    tw, th = box[2] - box[0], box[3] - box[1]
    # The digits sit low in the text box; the reported box is taller than the ink.
    draw.text((SIZE / 2 * SS - tw / 2 - box[0],
               SIZE / 2 * SS - th / 2 - box[1] - 1 * SS), text,
              font=font, fill="white")

    icon = image.resize((SIZE, SIZE), Image.LANCZOS)
    icon = icon.point(lambda v: 255 if v >= 128 else 0).convert("RGBA")
    white = Image.new("RGBA", (SIZE, SIZE), (255, 255, 255, 255))
    white.paste(icon, (0, 0), icon)
    white.save(OUT)
    print("%s  %dx%d" % (OUT, SIZE, SIZE))


if __name__ == "__main__":
    main()
