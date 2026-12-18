#!/usr/bin/env python3
"""Retro-Go의 화면 출력과 네 버튼을 점검하는 워크숍용 ROM을 만듭니다."""

import argparse
from pathlib import Path

# SM83 instructions. Start with the LCD off, install a solid sprite tile and
# set up its OAM entry. The background is disabled on the monochrome Game Boy.
INIT = bytes.fromhex("""
    f3 31 fe ff
    f0 40 cb 7f 28 06
    f0 44 fe 90 38 fa
    af e0 40
    21 00 80 06 10 3e ff
    22 05 20 fc
    21 00 fe 06 a0 af
    22 05 20 fc
    3e 58 ea 00 fe
    3e 54 ea 01 fe
    3e e4 e0 48
    3e 82 e0 40
    c3 00 02
""")

# Wait for the next VBlank before writing the sprite's coordinates or palette.
# Read the D-pad and buttons separately through JOYP. Values are active low.
# Move the sprite one pixel per frame and keep it inside the visible area.
LOOP = bytes.fromhex("""
    f0 44 fe 90 30 fa
    f0 44 fe 90 38 fa
    3e 20 e0 00 f0 00 f0 00 f0 00 47
    fa 01 fe
    cb 40 20 05 fe a0 28 01 3c
    cb 48 20 05 fe 08 28 01 3d
    ea 01 fe
    fa 00 fe
    cb 58 20 05 fe 98 28 01 3c
    cb 50 20 05 fe 10 28 01 3d
    ea 00 fe
    3e 10 e0 00 f0 00 f0 00 f0 00
    cb 47 20 06 3e 40 e0 48 18 08
    cb 4f 20 04 3e e4 e0 48
    c3 00 02
""")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()

    rom = bytearray(32 * 1024)
    rom[0x100:0x104] = bytes.fromhex("00 c3 50 01")
    rom[0x134:0x140] = b"MINIPACKDEMO"
    rom[0x150:0x150 + len(INIT)] = INIT
    rom[0x200:0x200 + len(LOOP)] = LOOP
    rom[0x14D] = (-sum(rom[0x134:0x14D]) - 25) & 0xFF
    rom[0x14E:0x150] = sum(rom).to_bytes(2, "big")

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(rom)
    print(f"버튼 테스트 ROM 생성 완료 — {args.output}")


if __name__ == "__main__":
    main()
