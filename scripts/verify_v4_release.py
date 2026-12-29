#!/usr/bin/env python3
"""
Verify and package OpenOSC-MemeDMM V4 release binaries:
  - 4x OPENOSC2 (.OSC) packages (ZT-706S / ZT-703S, CN / EN)
  - 4x stripped OPENOSC1 (-F1.OSC) universal images compatible with v0.22.4 & v0.24.x Recovery
  - 2x OpenOSC Recovery (.ZTK) images with full encrypt/decrypt round-trip and vector checks
  - SHA256SUMS.txt

License: GNU GPL v3.0
"""

import argparse
import hashlib
import pathlib
import shutil
import struct
import sys
import zlib

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")

OSC_TARGETS = [
    ("zt706s_meme_cn", "OpenOSC-Firmware-ZT706S.OSC", "OpenOSC-Meme-V4-CN-ZT706S.OSC", "OpenOSC-Meme-V4-CN-ZT706S-F1.OSC", "zt706s", "0.24.3-meme-v4-cn"),
    ("zt706s_meme_en", "OpenOSC-Firmware-ZT706S.OSC", "OpenOSC-Meme-V4-EN-ZT706S.OSC", "OpenOSC-Meme-V4-EN-ZT706S-F1.OSC", "zt706s", "0.24.3-meme-v4-en"),
    ("zt703s_meme_cn", "OpenOSC-Firmware-ZT703S.OSC", "OpenOSC-Meme-V4-CN-ZT703S.OSC", "OpenOSC-Meme-V4-CN-ZT703S-F1.OSC", "zt703s", "0.24.3-meme-v4-cn"),
    ("zt703s_meme_en", "OpenOSC-Firmware-ZT703S.OSC", "OpenOSC-Meme-V4-EN-ZT703S.OSC", "OpenOSC-Meme-V4-EN-ZT703S-F1.OSC", "zt703s", "0.24.3-meme-v4-en"),
]

ZTK_TARGETS = [
    ("zt706s_recovery", "OpenOSC-Recovery-ZT706S.ZTK", "706S"),
    ("recovery",        "OpenOSC-Recovery-ZT703S.ZTK", "703S"),
]


def main():
    parser = argparse.ArgumentParser(description="Verify & package OpenOSC-MemeDMM V4 binaries")
    parser.add_argument("--openosc-root", type=pathlib.Path, default=pathlib.Path.cwd(),
                        help="Path to patched OpenOSC checkout containing scripts/board_config.py")
    parser.add_argument("--build-dir", type=pathlib.Path, default=None,
                        help="PlatformIO build directory (default: <openosc-root>/.pio/build)")
    parser.add_argument("--out-dir", type=pathlib.Path, default=None,
                        help="Output directory for verified binaries (default: <openosc-root>/release-v4)")
    args = parser.parse_args()

    root = args.openosc_root.resolve()
    build_dir = (args.build_dir or (root / ".pio" / "build")).resolve()
    rel_dir = (args.out_dir or (root / "release-v4")).resolve()

    sys.path.insert(0, str(root / "scripts"))
    import board_config
    import package_image
    import bin_to_ztk

    rel_dir.mkdir(parents=True, exist_ok=True)

    print("=== VERIFYING & PACKAGING 4x OPENOSC2 (.OSC) + 4x OPENOSC1 (-F1.OSC) ===")
    bin_files = []
    for env_name, src_name, dst_f2_name, dst_f1_name, board_key, expected_ver in OSC_TARGETS:
        src = build_dir / env_name / src_name
        assert src.exists(), f"Missing built OSC: {src}"
        raw = src.read_bytes()
        board = board_config.load(board_key)

        magic, fmt, hdr_bytes, bid, img_off, img_len, img_crc, _res_count = package_image.PACKAGE.unpack_from(raw, 0)
        assert magic == b"OPENOSC2", f"{dst_f2_name}: bad magic {magic}"
        assert fmt == 2, f"{dst_f2_name}: bad format {fmt}"
        assert hdr_bytes == 256 and img_off == 256, f"{dst_f2_name}: unexpected header/offset {hdr_bytes}/{img_off}"
        assert bid == board.image_board_id, f"{dst_f2_name}: board_id 0x{bid:08X} != 0x{board.image_board_id:08X}"
        pkg_hdr_crc = struct.unpack_from("<I", raw, 252)[0]
        assert pkg_hdr_crc == zlib.crc32(raw[:252]), f"{dst_f2_name}: OPENOSC2 header CRC mismatch"

        img, _resources = package_image.unbundle(raw, board)
        assert len(img) == img_len and zlib.crc32(img) == img_crc, f"{dst_f2_name}: outer image CRC mismatch"

        package_image.check_image(img, board)
        m1, f1, h1, b1, _load1, _plen1, pcrc1, ver_raw = struct.unpack_from("<8s6I32s", img, 0)
        assert m1 == b"OPENOSC1" and f1 == 1 and h1 == package_image.HEADER_BYTES, f"{dst_f1_name}: bad OPENOSC1 header"
        assert b1 == board.image_board_id, f"{dst_f1_name}: inner board_id mismatch"
        ver_str = ver_raw.split(b"\x00", 1)[0].decode("ascii")
        assert ver_str == expected_ver, f"{dst_f1_name}: version {ver_str!r} != {expected_ver!r}"
        hdr_copy = bytearray(img[:h1])
        hdr_crc_stored = struct.unpack_from("<I", hdr_copy, 64)[0]
        struct.pack_into("<I", hdr_copy, 64, 0)
        assert zlib.crc32(hdr_copy) == hdr_crc_stored, f"{dst_f1_name}: OPENOSC1 header CRC32 mismatch"
        assert zlib.crc32(img[h1:]) == pcrc1, f"{dst_f1_name}: OPENOSC1 payload CRC32 mismatch"

        dst_f2 = rel_dir / dst_f2_name
        dst_f1 = rel_dir / dst_f1_name
        shutil.copy2(src, dst_f2)
        dst_f1.write_bytes(img)
        package_image.check_image(dst_f1.read_bytes(), board)

        bin_files.extend([dst_f2, dst_f1])
        print(f"  [OK] {dst_f2_name:34s} F2={len(raw):9d}B  F1={len(img):9d}B  board=0x{bid:08X}  ver={ver_str}")

    print("=== VERIFYING & PACKAGING 2x .ZTK RECOVERIES ===")
    for env_name, dst_name, model_name in ZTK_TARGETS:
        env_dir = build_dir / env_name
        ztks = list(env_dir.glob("*.ZTK")) + list(env_dir.glob("*.ztk"))
        assert ztks, f"Missing built ZTK in {env_dir}"
        src = ztks[0]
        raw = src.read_bytes()
        model = bin_to_ztk.MODELS[model_name.removesuffix("S")]
        header = bin_to_ztk.ZtkContainer.inspect(raw, model)
        plain = bin_to_ztk.ZtkContainer.unpack(raw, model)
        repacked = bin_to_ztk.ZtkContainer.pack(plain, model)
        assert repacked == raw, f"{dst_name}: ZTK round-trip mismatch!"
        sp, pc = struct.unpack_from("<II", plain, 0)
        assert 0x20000000 < sp <= 0x20020000 and (sp & 7) == 0, f"{dst_name}: invalid recovery SP 0x{sp:08X}"
        assert (pc & 1) == 1 and 0x08020000 <= (pc & ~1) < 0x08040000, f"{dst_name}: invalid recovery reset PC 0x{pc:08X}"

        dst = rel_dir / dst_name
        shutil.copy2(src, dst)
        bin_files.append(dst)
        print(f"  [OK] {dst_name:34s} size={len(raw):9d}B  model={header.model.name}  cksum=0x{header.checksum:04x}  round-trip=OK")

    sha_lines = [
        f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}"
        for p in sorted(bin_files, key=lambda x: x.name)
    ]
    sha_path = rel_dir / "SHA256SUMS.txt"
    sha_path.write_bytes(("\n".join(sha_lines) + "\n").encode("utf-8"))
    print("ALL 10 BINARY VERIFICATIONS PASSED!")


if __name__ == "__main__":
    main()
