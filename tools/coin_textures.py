"""Builds the textures of the coin that spins on the ranked result screen (plugins/shmupx/caravana/coin_*.png).

The two faces are the ShmupX Client token, scaled down; the glow and the gold ring repeat the effects
around the coin in the Client (room.css, .credits-coin).

Usage: python tools/coin_textures.py <shmupx-token-front.png> <shmupx-token-back.png>
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

OUTPUT = Path(__file__).resolve().parent.parent / "plugins" / "shmupx" / "caravana"
FACE_PX = 512
EFFECT_PX = 256
GOLD = (0xFF, 0xD7, 0x6A)
RING_STROKE_PX = 4
# Glow: white, as (radius fraction, alpha) stops of the Client's radial gradient.
GLOW_STOPS = ((0.0, 0x59), (0.45, 0x1F), (0.70, 0))


def glow_alpha(distance):
    for (start, from_alpha), (end, to_alpha) in zip(GLOW_STOPS, GLOW_STOPS[1:]):
        if distance <= end:
            return round(from_alpha + (to_alpha - from_alpha) * (distance - start) / (end - start))
    return 0


def glow():
    radius = EFFECT_PX / 2
    # The gradient reaches the corners of its box: distances are relative to the half diagonal.
    half_diagonal = radius * 2 ** 0.5
    alpha = Image.new("L", (EFFECT_PX, EFFECT_PX))
    alpha.putdata([glow_alpha(((x + 0.5 - radius) ** 2 + (y + 0.5 - radius) ** 2) ** 0.5 / half_diagonal)
                   for y in range(EFFECT_PX) for x in range(EFFECT_PX)])
    image = Image.new("RGBA", alpha.size, (255, 255, 255, 0))
    image.putalpha(alpha)
    return image


def ring():
    over = 4  # supersampling for a smooth edge
    size = EFFECT_PX * over
    image = Image.new("RGBA", (size, size), GOLD + (0,))
    ImageDraw.Draw(image).ellipse((0, 0, size - 1, size - 1), outline=GOLD + (255,), width=RING_STROKE_PX * over)
    return image.resize((EFFECT_PX, EFFECT_PX), Image.LANCZOS)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    for source, name in zip(sys.argv[1:], ("coin_front", "coin_back")):
        face = Image.open(source).convert("RGBA").resize((FACE_PX, FACE_PX), Image.LANCZOS)
        face.save(OUTPUT / f"{name}.png", optimize=True)
    glow().save(OUTPUT / "coin_glow.png", optimize=True)
    ring().save(OUTPUT / "coin_ring.png", optimize=True)


if __name__ == "__main__":
    main()
