#!/usr/bin/env python3
"""Read-only metadata audit. Never applies patches, decodes or writes firmware."""
import argparse
import hashlib
import json
import re
from pathlib import Path

STOCK_MD5 = "ed3093d8ac3239e442031782efe4ca7b"
MAX_JSON = 2 * 1024 * 1024
MAX_DAT = 32 * 1024 * 1024

def no_duplicates(items):
    d = {}
    for k, v in items:
        if k in d:
            raise ValueError("duplicate JSON key")
        d[k] = v
    return d

def number(v):
    if type(v) is not int or not 0 <= v <= 0xffffffff:
        raise ValueError("invalid integer")
    return v

def address(v):
    if not isinstance(v, str) or not re.fullmatch(r"0x[0-9a-fA-F]{1,8}", v):
        raise ValueError("invalid address")
    return int(v, 16)

def audit_ops(ops, base, size):
    if not isinstance(ops, list) or len(ops) > 10000:
        raise ValueError("invalid operations")
    ranges = []
    copies = 0
    for o in ops:
        if not isinstance(o, dict):
            raise ValueError("invalid operation")
        at = address(o["at"]) - base
        if set(o) == {"at", "hex"}:
            h = o["hex"]
            if not isinstance(h, str) or not re.fullmatch(r"(?:[0-9a-fA-F]{2})+", h):
                raise ValueError("invalid hex")
            n = len(h) // 2
        elif set(o) == {"at", "copy_from", "len"}:
            n = number(o["len"])
            src = address(o["copy_from"]) - base
            # Bounds relative to declared target, NOT proof of stock source size.
            if src < 0 or src + n > size:
                raise ValueError("copy outside declared image")
            copies += 1
        else:
            raise ValueError("unknown operation schema")
        if n <= 0 or at < 0 or at + n > size:
            raise ValueError("write outside declared image")
        ranges.append((at, at+n))
    ranges.sort()
    end = unique = overlaps = 0
    for lo, hi in ranges:
        overlaps += int(lo < end)
        unique += max(0, hi - max(end, lo))
        end = max(end, hi)
    return {"operations": len(ranges), "copy_ops": copies,
            "literal_ops": len(ranges)-copies,
            "requested_bytes": sum(hi-lo for lo,hi in ranges),
            "unique_target_bytes": unique, "overlapping_ops": overlaps}

def audit(p):
    if not isinstance(p, dict) or p["input"]["file"] != "705J141.dat" or p["input"]["md5"] != STOCK_MD5:
        raise ValueError("unexpected target")
    base, size = number(p["load_address"]), number(p["image_size"])
    if base != 0x20005000 or not 0 < size <= 16*1024*1024 or base+size > 2**32:
        raise ValueError("unexpected image bounds")
    main = audit_ops(p["ops"], base, size)
    boot = None
    if "bootstrap" in p:
        boot = audit_ops(p["bootstrap"]["ops"], 0, 65536)
    return {"target": "705J141.dat", "main": main, "bootstrap": boot,
            "bootstrap_section_present": "bootstrap" in p,
            "policy": "BLOCK_BOOTSTRAP_SECTION" if "bootstrap" in p else "HOLD_UNVERIFIED",
            "deployment_authorized": False,
            "scope": "declared decoded-image writes only; no flash map or recovery proof"}

def read_limited(path, limit):
    with Path(path).open("rb") as f:
        b = f.read(limit+1)
    if len(b) > limit:
        raise ValueError("input too large")
    return b

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("patch", type=Path)
    parser.add_argument("--stock", type=Path, help="optional locally obtained official DAT")
    args = parser.parse_args()
    try:
        b = read_limited(args.patch, MAX_JSON)
        result = audit(json.loads(b, object_pairs_hook=no_duplicates))
        result["patch_sha256"] = hashlib.sha256(b).hexdigest()
        if args.stock:
            stock = read_limited(args.stock, MAX_DAT)
            md5 = hashlib.md5(stock).hexdigest()
            result["stock"] = {"bytes":len(stock), "md5":md5,
                               "sha256":hashlib.sha256(stock).hexdigest(),
                               "matches_upstream_md5": md5 == STOCK_MD5}
            if md5 != STOCK_MD5:
                result["policy"] = "BLOCK_STOCK_MISMATCH"
        print(json.dumps(result, indent=2))
        return 3  # always hold deployment, even valid metadata
    except (OSError, ValueError, TypeError, KeyError, OverflowError) as e:
        print(json.dumps({"policy":"BLOCK_INVALID_INPUT","deployment_authorized":False,
                          "error":str(e)}))
        return 2

if __name__ == "__main__":
    raise SystemExit(main())
