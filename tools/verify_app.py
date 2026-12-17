#!/usr/bin/env python3
"""Independent checks for this project's non-split, manual-start ICAP ABI 3 probe."""
import hashlib
import json
import pathlib
import struct
import sys
import zlib

HEADER = struct.Struct("<IHHIIIIIIII16sII")
LIMIT = 80 * 1024  # conservative target from upstream IC-705 Q65 example, not a measured limit

def require(condition, message):
    if not condition:
        raise ValueError(message)

def verify(raw):
    require(len(raw) >= HEADER.size, "truncated header")
    (magic, abi, hdr, models, fw, load, bss, entry, count, stack, crc,
     name, flags, seg2) = HEADER.unpack_from(raw)
    require((magic, abi, hdr, models) == (0x50414349, 3, 64, 1), "wrong ICAP header")
    require(fw == 0 and flags == 0 and seg2 == 0, "unexpected build restriction, flags or segment")
    require(name == b"WTRXPROB".ljust(16, b"\0"), "wrong app name")
    require(stack == 4096 and 0 < load and load % 4 == 0, "invalid image/stack")
    require(load + bss <= LIMIT, "image+BSS exceeds provisional budget")
    require(entry % 4 == 0 and entry < load, "bad ARM entry")
    require(count <= load // 4, "too many relocations")
    require(len(raw) == hdr + load + 4 * count, "incorrect file size")
    body = raw[hdr:]
    require(zlib.crc32(body) & 0xffffffff == crc, "CRC mismatch")
    offsets = [x[0] for x in struct.iter_unpack("<I", body[load:])]
    require(offsets == sorted(set(offsets)), "unordered/duplicate relocations")
    for off in offsets:
        require(off % 4 == 0 and off + 4 <= load, "relocation outside image")
        require(struct.unpack_from("<I", body, off)[0] <= load + bss, "relocation target outside app")
    return dict(abi=abi, models=models, name="WTRXPROB", file_bytes=len(raw),
                image_bytes=load, bss_bytes=bss, stack_bytes=stack, relocations=count,
                entry=entry, flags=flags, crc32=f"{crc:08x}", sha256=hashlib.sha256(raw).hexdigest(),
                provisional_image_bss_limit=LIMIT)

def selftest():
    body = struct.pack("<III", 0, 4, 4)
    raw = HEADER.pack(0x50414349,3,64,1,0,8,8,0,1,4096,
                      zlib.crc32(body),b"WTRXPROB".ljust(16,b"\0"),0,0)+body
    require(verify(raw)["image_bytes"] == 8, "valid fixture rejected")
    for index in (0,4,8,16,23,32,36,40,56,60,64):
        bad = bytearray(raw)
        bad[index] ^= 1
        try:
            verify(bad)
        except ValueError:
            continue
        raise AssertionError(f"accepted corruption at {index}")
    try:
        verify(raw[:-1])
    except ValueError:
        pass
    else:
        raise AssertionError("accepted truncation")
    print("PASS: 13 synthetic format checks")

if __name__ == "__main__":
    if sys.argv[1:] == ["--self-test"]:
        selftest()
    elif len(sys.argv) == 2:
        print(json.dumps(verify(pathlib.Path(sys.argv[1]).read_bytes()), indent=2))
    else:
        sys.exit("usage: verify_app.py APP | --self-test")
