#!/usr/bin/env python3
"""Generate deterministic placeholder 4bpp SNES tile/sprite planar blobs."""

import argparse
from pathlib import Path


def make_4bpp_tile(pattern: int) -> bytes:
    out = bytearray(32)
    for y in range(8):
        bp0 = (pattern * 17 + y * 31) & 0xFF
        bp1 = (pattern * 53 + y * 13) & 0xFF
        bp2 = (pattern * 97 + y * 7) & 0xFF
        bp3 = (pattern * 131 + y * 3) & 0xFF
        out[y * 2] = bp0
        out[y * 2 + 1] = bp1
        out[16 + y * 2] = bp2
        out[16 + y * 2 + 1] = bp3
    return bytes(out)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--out-dir", type=Path, required=True)
    args = parser.parse_args()
    args.out_dir.mkdir(parents=True, exist_ok=True)

    tiles = bytearray()
    for i in range(64):
        tiles.extend(make_4bpp_tile(i))
    (args.out_dir / "tiles_iso.pic").write_bytes(tiles)

    sprites = bytearray()
    for i in range(32):
        sprites.extend(make_4bpp_tile(i + 64))
    (args.out_dir / "sprites.pic").write_bytes(sprites)

    # 16 BGR555 entries (32 bytes) baseline palettes
    pal = bytearray(32)
    (args.out_dir / "tiles_iso.pal").write_bytes(pal)
    (args.out_dir / "sprites.pal").write_bytes(pal)


if __name__ == "__main__":
    main()