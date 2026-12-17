# Read-only patch audit — 2026-12-17

Recovery policy supersedes deployment. No device writes, patch application, firmware decoding, repacking, or bootloader modification in this phase. Official download requires user review of Icom terms, including restrictions on modification and redistribution. Official DAT not acquired or hashed. Source: https://www.icom.co.jp/support/drivers/9157/ (J141, 2026-12-04).

## Public upstream metadata reviewed
Repository sq6emm/icom-custom-firmware commit 1c954fca97da861c015561cf878a70a260610f60, patches/705J141_20261204v17.json blob 4d61ff94876d8febe5ca8ebb87248c2965207ac5.
- Main declared base 0x20005000, size 3,648,512 B; 512 operations (350 literals, 162 copies), 100,450 requested/unique target bytes, no overlapping or out-of-declared-bounds writes.
- Bootstrap declared size 65,536 B (upstream tool), 20 operations (12 literals, 8 copies), 1,545 requested/unique target bytes, no overlaps or out-of-declared-bounds writes.
- Upstream README explicitly states bootloader rewrite and external programmer recovery risk. Upstream patcher treats bootstrap as separate from main; repack doc says updater writes it to flash sector 0. Reject this package under project recovery policy.
- Counts are metadata-derived, not actual differing byte counts or physical flash write map. Copy source validity vs actual stock image unverified. Main modifications may themselves affect update/boot/calibration; absence of bootstrap section cannot establish safety.

## Audit tool
python3 tools/audit_patch.py /path/to/local/patch.json [--stock /path/to/local/705J141.dat]
No writes or network access. JSON report, exit 3 = hold (including structurally valid), exit 2 = invalid. Optional local stock hashing checks upstream MD5 only; SHA256 is recorded for provenance, not proof of official origin. No pass-to-deploy path. Do not commit official DAT or decoded/modified firmware.
Synthetic unit tests run in existing CI, no device or official firmware required. Upstream metadata above was independently counted from public JSON; tool execution against actual file is a separate check.

## Next gate
Obtain authorized official reference locally after reviewing terms. Establish actual stock update/recovery behavior and protected regions before any device test. Do not remove bootstrap operations and assume remaining patch is safe. Existing diagnostic APP and P2P model unchanged; no new CFW deployment.
