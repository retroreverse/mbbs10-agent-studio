"""Pure-Python PKLITE v1.15 (-e, small & large model) detector and unpacker.

Extracts the uncompressed 16-bit DOS MZ load image, relocation groups, entry
point, clock-derived 16-bit XOR seed (`xor_seed`), and any trailing overlay
(such as a Borland TD16 `FB52` debug table) directly from the user's binary.
"""
from __future__ import annotations

import struct
from typing import Any, Dict, List, Tuple


class PkliteError(ValueError):
    """Raised when a binary is not a supported PKLITE v1.15 executable."""


def _bits_tuple(val: int, width: int) -> Tuple[int, ...]:
    return tuple((val >> (width - 1 - i)) & 1 for i in range(width))


# PKLITE v1.15 large-model Huffman length codes
_LLEN: Dict[int, Tuple[int, ...]] = {
    2: _bits_tuple(2, 2),
    3: _bits_tuple(3, 2),
    4: _bits_tuple(0, 3),
    5: _bits_tuple(2, 4),
    6: _bits_tuple(3, 4),
    7: _bits_tuple(4, 4),
    8: _bits_tuple(10, 5),
    9: _bits_tuple(11, 5),
    10: _bits_tuple(12, 5),
}


def _init_llen() -> None:
    five = {1: _bits_tuple(13, 5), 2: _bits_tuple(14, 5), 3: _bits_tuple(15, 5)}
    tab_a = {2: 11, 3: 12, 4: 25, 10: 13, 11: 14, 12: 15}
    tab_b = {2: 16, 3: 17, 4: 18, 10: 19, 11: 20, 12: 21, 13: 22, 14: 23, 15: 24}

    def walk(
        tab: Dict[int, int],
        start: Dict[int, Tuple[int, ...]],
        nxt: Dict[int, Tuple[int, ...]],
    ) -> Dict[int, Tuple[int, ...]]:
        out: Dict[int, Tuple[int, ...]] = {}
        for r, pre in start.items():
            for b0 in (0, 1):
                x = r * 2 + b0
                p = pre + (b0,)
                if x < 5:
                    out[tab[x]] = p
                else:
                    for b1 in (0, 1):
                        y = x * 2 + b1
                        q = p + (b1,)
                        if y in tab:
                            out[tab[y]] = q
                        else:
                            nxt[y & 3] = q
        return out

    nxt_a: Dict[int, Tuple[int, ...]] = {}
    _LLEN.update(walk(tab_a, five, nxt_a))
    nxt_b: Dict[int, Tuple[int, ...]] = {}
    _LLEN.update(walk(tab_b, nxt_a, nxt_b))


_init_llen()

# PKLITE v1.15 small-model Huffman length codes
_SLEN: Dict[int, Tuple[int, ...]] = {
    3: _bits_tuple(0, 2),
    2: _bits_tuple(2, 3),
    10: _bits_tuple(3, 3),
    4: _bits_tuple(4, 3),
    5: _bits_tuple(5, 3),
    6: _bits_tuple(12, 4),
    7: _bits_tuple(13, 4),
    8: _bits_tuple(14, 4),
    9: _bits_tuple(15, 4),
}

# Offset high-byte Huffman codes (shared by small and large models)
_OFF: Dict[int, Tuple[int, ...]] = {0: (1,)}
for _v, _x in ((1, 0), (2, 1)):
    _OFF[_v] = (0,) + _bits_tuple(_x, 3)
for _v, _x in ((3, 4), (4, 5), (5, 6), (6, 7)):
    _OFF[_v] = (0,) + _bits_tuple(_x, 4)
for _x in range(16, 23):
    _OFF[_x - 9] = (0,) + _bits_tuple(_x, 5)
for _x in range(46, 64):
    _OFF[_x & ~0x20] = (0,) + _bits_tuple(_x, 6)

_ILLEN = {v: k for k, v in _LLEN.items()}
_ISLEN = {v: k for k, v in _SLEN.items()}
_IOFF = {v: k for k, v in _OFF.items()}


class _BitReader:
    def __init__(self, data: bytes, pos: int) -> None:
        self.data = data
        self.pos = pos
        self.word = 0
        self.rem = 0
        self._refill()

    def _refill(self) -> None:
        if self.pos + 2 > len(self.data):
            raise PkliteError("Unexpected EOF while reading PKLITE bitstream")
        self.word = struct.unpack_from("<H", self.data, self.pos)[0]
        self.pos += 2
        self.rem = 16

    def bit(self) -> int:
        b = self.word & 1
        self.word >>= 1
        self.rem -= 1
        if self.rem == 0:
            self._refill()
        return b

    def byte(self) -> int:
        if self.pos >= len(self.data):
            raise PkliteError("Unexpected EOF while reading PKLITE byte")
        val = self.data[self.pos]
        self.pos += 1
        return val

    def code(self, table: Dict[Tuple[int, ...], int]) -> int:
        seq: Tuple[int, ...] = ()
        while seq not in table:
            if len(seq) > 16:
                raise PkliteError("Invalid Huffman code in PKLITE stream")
            seq += (self.bit(),)
        return table[seq]


def is_pklite115(data: bytes) -> bool:
    """Return True if `data` appears to be a PKLITE v1.15 (-e) DOS MZ executable."""
    if len(data) < 0x330 or data[:2] != b"MZ":
        return False
    # Standard PKLITE v1.15 header signature at offset 0x1C: version 1.15 (0x0F), flags 0x11 or 0x31
    if data[0x1C] == 0x0F and data[0x1D] in (0x11, 0x31):
        return True
    if b"PKLITE" in data[:0x60] and data[0x1D] in (0x11, 0x31):
        return True
    return False


def unpack_pklite115(data: bytes) -> Dict[str, Any]:
    """Unpack a PKLITE v1.15 (-e, small or large model) DOS MZ executable.

    Returns a dictionary containing:
      - `img`: unpacked flat MZ load image bytes
      - `groups`: relocation groups (0x0FFF-paragraph buckets)
      - `entry`: `(ss, sp, cs, ip)`
      - `tail`: trailing overlay bytes after MZ image (e.g. Borland TD16 FB52)
      - `is_large`: bool
      - `total_paras`, `packed_paras`, `minalloc`, `xor_seed`: int
    """
    if len(data) < 0x330 or data[:2] != b"MZ":
        raise PkliteError("Not a valid DOS MZ executable for PKLITE v1.15")

    mz = struct.unpack_from("<14H", data, 0)
    mz_len = mz[2] * 512 - (512 - mz[1] if mz[1] else 0)
    if mz_len > len(data):
        raise PkliteError(f"MZ length {mz_len:#x} exceeds file size {len(data):#x}")

    ver_flags = data[0x1D]
    if ver_flags not in (0x11, 0x31):
        raise PkliteError(f"Unsupported PKLITE version flags {ver_flags:#04x}")
    is_large = ver_flags == 0x31
    stream_off = 0x320 if is_large else 0x260
    pad_off = 0x312 if is_large else 0x256

    total_paras = struct.unpack_from("<H", data, 0x61)[0]
    packed_paras = struct.unpack_from("<H", data, 0x64)[0]
    xor_raw = struct.unpack_from("<H", data, pad_off)[0]
    xor_seed = xor_raw ^ packed_paras

    reader = _BitReader(data, stream_off)
    out = bytearray()
    if is_large:
        while True:
            if not reader.bit():
                rem = reader.rem
                out.append(reader.byte() ^ rem)
                continue
            length = reader.code(_ILLEN)
            if length == 25:
                extra = reader.byte()
                if extra == 0xFE:
                    continue
                if extra == 0xFF:
                    end_pos = reader.pos
                    break
                length += extra
            hi = reader.code(_IOFF) if length != 2 else 0
            dist = (hi << 8) | reader.byte()
            if dist <= 0 or dist > len(out):
                raise PkliteError(f"Back-reference distance {dist} out of range (len={len(out)})")
            for _ in range(length):
                out.append(out[-dist])
    else:
        while True:
            if not reader.bit():
                rem = reader.rem
                out.append(reader.byte() ^ rem)
                continue
            length = reader.code(_ISLEN)
            if length == 10:
                extra = reader.byte()
                if extra == 0xFF:
                    end_pos = reader.pos
                    break
                length += extra
            hi = reader.code(_IOFF) if length != 2 else 0
            dist = (hi << 8) | reader.byte()
            if dist <= 0 or dist > len(out):
                raise PkliteError(f"Back-reference distance {dist} out of range (len={len(out)})")
            for _ in range(length):
                out.append(out[-dist])

    pos = end_pos
    groups: List[List[int]] = []
    while True:
        if pos + 2 > len(data):
            raise PkliteError("Unexpected EOF reading PKLITE relocation groups")
        cnt = struct.unpack_from("<H", data, pos)[0]
        pos += 2
        if cnt == 0xFFFF:
            break
        if pos + 2 * cnt > len(data):
            raise PkliteError("Unexpected EOF reading PKLITE relocation entries")
        groups.append(list(struct.unpack_from(f"<{cnt}H", data, pos)))
        pos += 2 * cnt

    if pos + 8 > len(data):
        raise PkliteError("Unexpected EOF reading PKLITE entry trailer")
    entry = struct.unpack_from("<4H", data, pos)
    pos += 8
    if pos != mz_len:
        raise PkliteError(f"PKLITE trailer end {pos:#x} != MZ length {mz_len:#x}")

    return {
        "img": bytes(out),
        "groups": groups,
        "entry": entry,
        "tail": data[pos:],
        "is_large": is_large,
        "total_paras": total_paras,
        "packed_paras": packed_paras,
        "minalloc": mz[5],
        "xor_seed": xor_seed,
    }


def build_unpacked_mz_exe(
    img: bytes,
    groups: List[List[int]],
    entry: Tuple[int, int, int, int],
    minalloc: int = 0x100,
) -> bytes:
    """Reconstruct a standard unpacked 16-bit DOS MZ EXE (without overlay tail) for Ghidra."""
    relocs: List[Tuple[int, int]] = []
    for gi, grp in enumerate(groups):
        base_linear = gi * 0x0FFF * 16
        for rem in grp:
            linear = base_linear + rem
            seg = (linear >> 4) & 0xFFFF
            off = linear & 0xF
            relocs.append((off, seg))

    e_lfarlc = 0x1C
    reloc_bytes = b"".join(struct.pack("<HH", off, seg) for off, seg in relocs)
    hdr_raw_len = e_lfarlc + len(reloc_bytes)
    e_cparhdr = (hdr_raw_len + 15) // 16
    hdr_len = e_cparhdr * 16
    mz_len = hdr_len + len(img)
    e_cblp = mz_len % 512
    e_cp = (mz_len + 511) // 512
    e_ss, e_sp, e_cs, e_ip = entry

    hdr = struct.pack(
        "<14H",
        0x5A4D,
        e_cblp,
        e_cp,
        len(relocs),
        e_cparhdr,
        minalloc,
        0xFFFF,
        e_ss,
        e_sp,
        0,
        e_ip,
        e_cs,
        e_lfarlc,
        0,
    )
    return (hdr + reloc_bytes).ljust(hdr_len, b"\x00") + img
