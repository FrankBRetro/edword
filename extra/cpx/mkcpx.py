#!/usr/bin/env python3
"""mkcpx.py - FCOLOUR.CPX from the linked program: the 512-byte CPX header
in front of it (XControl's CPXHEAD), and the program made to start at
cpxstart.S's first instruction.

    python3 mkcpx.py fcolour.prg FCOLOUR.CPX

MIT licence, (c) 2026 Francis C Bullen
"""
import struct
import sys

CPX_ID = b'FCOL'
VERSION = 0x0100                 # 1.00
ICON_TEXT = b'FColour'
TITLE = b'Colour Setup'
BOOTINIT = 2                     # flags: setonly 1, bootinit 2, resident 4

# 32 x 24 icon: a window of swatches with a light and dark 3D edge
ICON = """
................................
..############################..
..#..........................#..
..#.########################.#..
..#.#......................#.#..
..#.#.####..####..####..##.#.#..
..#.#.####..#..#..#.#...##.#.#..
..#.#.####..#..#..##.#..##.#.#..
..#.#.####..####..####..##.#.#..
..#.#......................#.#..
..#.#.####..####..####..##.#.#..
..#.#.#.#.#.####..#..#..##.#.#..
..#.#.##.##.####..#..#..##.#.#..
..#.#.####..####..####..##.#.#..
..#.#......................#.#..
..#.########################.#..
..#..........................#..
..#..######..........######..#..
..#..#....#..........#....#..#..
..#..######..........######..#..
..#..........................#..
..############################..
................................
................................
"""


def icon_words():
    rows = [r for r in ICON.strip('\n').split('\n')]
    rows = (rows + ['.' * 32] * 24)[:24]
    words = []
    for r in rows:
        r = (r + '.' * 32)[:32]
        bits = 0
        for c in r:
            bits = (bits << 1) | (c == '#')
        words += [bits >> 16, bits & 0xFFFF]
    return words


def header():
    h = struct.pack('>HH', 100, BOOTINIT)
    h += CPX_ID
    h += struct.pack('>H', VERSION)
    h += ICON_TEXT.ljust(14, b'\0')[:14]
    h += struct.pack('>48H', *icon_words())
    h += struct.pack('>H', 0x2000)       # icon colour (as Atari's)
    h += TITLE.ljust(18, b'\0')[:18]
    h += struct.pack('>H', 0x1180)       # title colour
    h += b'\0' * 64                      # non-volatile buffer
    h += b'\0' * 306
    assert len(h) == 512, len(h)
    return h


def main():
    src, dst = sys.argv[1], sys.argv[2]
    p = bytearray(open(src, 'rb').read())
    magic, tlen, dlen, blen, slen = struct.unpack('>Hllll', p[:18])
    if magic != 0x601A:
        sys.exit('%s: not a TOS program' % src)
    text = p[28:28 + tlen]
    data = p[28 + tlen:28 + tlen + dlen]
    rest = p[28 + tlen + dlen + slen:]  # the relocation table (symbols dropped)
    # where cpxstart.S begins: its "bra.s +4; TMZX" marker
    at = text.find(b'\x60\x04TMZX')
    if at < 0:
        sys.exit('%s: no TMZX marker (link cpxstart.o first)' % src)
    if at:
        # the linker put a header (MiNT's extended one) first: XControl
        # jumps to the very first byte, so make that a branch to us
        text[0:4] = struct.pack('>Hh', 0x6000, at - 2)
    if data[:2] not in (b'\0\0', b'TZ'):
        print('warning: the DATA segment does not start with save_area')
    out = bytearray(p[:28])
    struct.pack_into('>l', out, 14, 0)  # no symbols
    out += text + data + rest
    open(dst, 'wb').write(header() + bytes(out))
    print('%s: text %d, data %d, bss %d bytes; start %s' %
          (dst, tlen, dlen, blen, 'at 0' if not at else 'branched to %d' % at))


if __name__ == '__main__':
    main()
