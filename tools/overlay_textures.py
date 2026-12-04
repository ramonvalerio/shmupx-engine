#!/usr/bin/env python3
"""Draws the textures of the in-game overlay (plugins/shmupx/overlay/)."""

from pathlib import Path

from PIL import Image, ImageDraw

SCALE = 4  # supersampling for smooth edges
WIDTH, HEIGHT = 96, 60
OUTPUT = Path(__file__).resolve().parent.parent / "plugins" / "shmupx" / "overlay"


def eye() -> Image.Image:
    """The "people watching" eye: a white almond outline with an iris."""
    w, h = WIDTH * SCALE, HEIGHT * SCALE
    mask = Image.new("L", (w, h), 0)
    draw = ImageDraw.Draw(mask)
    # the almond is the overlap of two circles of the same radius
    half_w, half_h = w / 2 - 2 * SCALE, h / 2 - 3 * SCALE
    radius = (half_w * half_w + half_h * half_h) / (2 * half_h)

    def almond(inset: float) -> Image.Image:
        layers = []
        for center_y in (h / 2 - half_h + radius, h / 2 + half_h - radius):
            layer = Image.new("L", (w, h), 0)
            r = radius - inset
            ImageDraw.Draw(layer).ellipse((w / 2 - r, center_y - r, w / 2 + r, center_y + r), fill=255)
            layers.append(layer)
        return Image.composite(layers[0], Image.new("L", (w, h), 0), layers[1])

    mask.paste(255, mask=almond(0))
    mask.paste(0, mask=almond(7 * SCALE))
    draw = ImageDraw.Draw(mask)
    iris = 13 * SCALE
    draw.ellipse((w / 2 - iris, h / 2 - iris, w / 2 + iris, h / 2 + iris), fill=255)
    glint = 4 * SCALE
    draw.ellipse((w / 2 + 2 * SCALE, h / 2 - 8 * SCALE, w / 2 + 2 * SCALE + glint, h / 2 - 8 * SCALE + glint), fill=0)
    image = Image.new("RGBA", (w, h), (255, 255, 255, 0))
    image.putalpha(mask)
    return image.resize((WIDTH, HEIGHT), Image.LANCZOS)


def main() -> None:
    OUTPUT.mkdir(parents=True, exist_ok=True)
    eye().save(OUTPUT / "eye.png")
    print(OUTPUT / "eye.png")


if __name__ == "__main__":
    main()
