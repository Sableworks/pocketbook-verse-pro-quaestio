#!/usr/bin/env python3
"""Write a high-contrast 256x256 launcher PNG (parchment field, ink tablet, Q)."""
from __future__ import annotations

import os
import struct
import zlib


def chunk(tag: bytes, data: bytes) -> bytes:
    crc = zlib.crc32(tag + data) & 0xFFFFFFFF
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", crc)


def main() -> None:
    n = 256
    parchment = (243, 237, 224)
    ink = (28, 20, 12)
    accent = (140, 59, 42)
    rows = []
    for y in range(n):
        row = []
        for x in range(n):
            rgb = parchment
            # outer tablet
            if 28 <= x <= 227 and 28 <= y <= 227:
                rgb = ink
            if 40 <= x <= 215 and 40 <= y <= 215:
                rgb = parchment
            # meander bars
            if 48 <= y <= 56 and 52 <= x <= 203:
                rgb = accent if ((x // 10) % 2 == 0) else ink
            if 200 <= y <= 208 and 52 <= x <= 203:
                rgb = accent if ((x // 10) % 2 == 0) else ink
            # crude Q
            cx, cy, r = 128, 124, 46
            dx, dy = x - cx, y - cy
            d2 = dx * dx + dy * dy
            if 34 * 34 <= d2 <= 46 * 46:
                rgb = ink
            if 150 <= x <= 168 and 150 <= y <= 188 and abs((x - 150) - (y - 150)) < 8:
                rgb = ink
            row.extend(rgb)
        rows.append(b"\x00" + bytes(row))
    raw = b"".join(rows)
    png = b"\x89PNG\r\n\x1a\n"
    png += chunk(b"IHDR", struct.pack(">IIBBBBB", n, n, 8, 2, 0, 0, 0))
    png += chunk(b"IDAT", zlib.compress(raw, 9))
    png += chunk(b"IEND", b"")
    here = os.path.dirname(os.path.abspath(__file__))
    out = os.path.join(os.path.dirname(here), "quaestio.png")
    with open(out, "wb") as f:
        f.write(png)
    print("wrote", out, len(png), "bytes")


if __name__ == "__main__":
    main()
