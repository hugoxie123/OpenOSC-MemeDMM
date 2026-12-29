#!/usr/bin/env python3
"""
Generate subset LVGL bitmap fonts for OpenOSC-MemeDMM V4 from meme_card.cpp
and verify zero missing glyphs and zero pixel overflow within the 312x188 card.

License: GNU GPL v3.0 (derived from OpenOSC build tooling)
Requires: Node.js (`npx lv_font_conv`) and local TrueType/OpenType font files.
"""

import argparse
import pathlib
import re
import shutil
import subprocess
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def extract_strings(block: str):
    heads, subs, banners = [], [], []
    for line in block.splitlines():
        raw_lits = [m.replace("\\n", "\n") for m in re.findall(r'"((?:[^"\\]|\\.)*)"', line)]
        if not raw_lits:
            continue
        if "s.headline" in line:
            heads.extend(raw_lits)
        elif "s.subtitle" in line:
            subs.extend(raw_lits)
        elif "s.banner" in line:
            banners.extend(raw_lits)
    return heads, subs, banners


def non_ascii_symbols(strings):
    chars = set()
    for s in strings:
        for ch in s:
            if ord(ch) > 0x7E and ch != "\n":
                chars.add(ch)
    return "".join(sorted(chars))


def run_lv_font_conv(npx_bin: str, ttf: pathlib.Path, size: int, symbols: str, name: str, out_path: pathlib.Path):
    if not ttf.exists():
        raise SystemExit(f"Font file not found: {ttf}")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    cmd = [
        npx_bin, "--yes", "lv_font_conv",
        "--font", str(ttf),
        "--size", str(size),
        "--bpp", "4",
        "--range", "0x20-0x7E",
    ]
    if symbols:
        cmd += ["--symbols", symbols]
    cmd += [
        "--format", "lvgl",
        "--lv-include", "lvgl.h",
        "--no-kerning",
        "--lv-font-name", name,
        "-o", str(out_path),
    ]
    print(f"Generating {out_path.name} ({size}px, {len(symbols)} extra glyphs)...")
    res = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8")
    if res.returncode != 0:
        print("STDOUT:", res.stdout)
        print("STDERR:", res.stderr)
        sys.exit(res.returncode)


def parse_lvgl_font(path: pathlib.Path):
    txt = path.read_text(encoding="utf-8")
    lh = int(re.search(r"\.line_height\s*=\s*(\d+)", txt).group(1))
    advs = [int(m) for m in re.findall(r"\.adv_w\s*=\s*(\d+)", txt)]
    widths = {}
    ulists = {}
    for m in re.finditer(r"static const uint16_t unicode_list_(\d+)\[\]\s*=\s*\{([^}]*)\}", txt, re.S):
        idx = int(m.group(1))
        vals = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(2))]
        ulists[idx] = vals
    cmap_block = re.search(r"static const lv_font_fmt_txt_cmap_t cmaps\[\]\s*=\s*\{(.*?)\};", txt, re.S)
    for cm in re.finditer(r"\{([^{}]+)\}", cmap_block.group(1)):
        body = cm.group(1)
        rs = int(re.search(r"\.range_start\s*=\s*(\d+)", body).group(1))
        rl = int(re.search(r"\.range_length\s*=\s*(\d+)", body).group(1))
        gid = int(re.search(r"\.glyph_id_start\s*=\s*(\d+)", body).group(1))
        ul_m = re.search(r"\.unicode_list\s*=\s*(NULL|unicode_list_(\d+))", body)
        if ul_m.group(1) == "NULL":
            for i in range(rl):
                widths[chr(rs + i)] = advs[gid + i] / 16.0
        else:
            ll = int(re.search(r"\.list_length\s*=\s*(\d+)", body).group(1))
            ul = ulists[int(ul_m.group(2))]
            for i in range(ll):
                widths[chr(rs + ul[i])] = advs[gid + i] / 16.0
    return widths, lh


def verify_group(label, strings, font_widths, lh, max_px, max_h, line_space=0):
    missing = set()
    max_seen_w = 0.0
    worst_w = ""
    max_seen_h = 0
    failures = []
    for s in strings:
        lines = s.split("\n")
        total_h = len(lines) * lh + max(0, len(lines) - 1) * line_space
        if total_h > max_seen_h:
            max_seen_h = total_h
        if total_h > max_h:
            failures.append((f"HEIGHT {total_h}px > {max_h}px", s))
        for line in lines:
            w = 0.0
            for ch in line:
                if ch not in font_widths:
                    missing.add(ch)
                else:
                    w += font_widths[ch]
            if w > max_seen_w:
                max_seen_w = w
                worst_w = line
            if w > max_px:
                failures.append((f"WIDTH {w:.1f}px > {max_px}px", line))
    print(f"[{label}] count={len(strings)} missing={len(missing)} max_w={max_seen_w:.1f}/{max_px}px ({worst_w!r}) max_h={max_seen_h}/{max_h}px")
    if missing:
        print(f"  MISSING GLYPHS: {sorted(missing)}")
    for msg, item in failures:
        print(f"  FAIL {msg}: {item!r}")
    return len(missing) == 0 and len(failures) == 0


def main():
    parser = argparse.ArgumentParser(description="Build & verify LVGL subset fonts for OpenOSC-MemeDMM V4")
    parser.add_argument("--openosc-root", type=pathlib.Path, default=pathlib.Path.cwd(),
                        help="Path to patched OpenOSC checkout (default: current directory)")
    parser.add_argument("--en-bold", type=pathlib.Path, required=True,
                        help="Path to bold Latin TTF/OTF font (e.g. IBMPlexSans-Bold.ttf or NotoSans-Bold.ttf)")
    parser.add_argument("--en-semi", type=pathlib.Path, required=True,
                        help="Path to semibold Latin TTF/OTF font")
    parser.add_argument("--cn-bold", type=pathlib.Path, required=True,
                        help="Path to bold Simplified Chinese TTF/OTF font (e.g. NotoSansSC-Bold.ttf)")
    parser.add_argument("--cn-semi", type=pathlib.Path, required=True,
                        help="Path to semibold Simplified Chinese TTF/OTF font (e.g. NotoSansSC-SemiBold.ttf)")
    parser.add_argument("--en-head-size", type=int, default=34,
                        help="Pixel size for openosc_meme_en_36 (default: 34)")
    args = parser.parse_args()

    npx_bin = shutil.which("npx") or shutil.which("npx.cmd")
    if not npx_bin:
        raise SystemExit("`npx` not found in PATH. Install Node.js to run lv_font_conv.")

    root = args.openosc_root.resolve()
    meme_cpp = root / "src" / "ui" / "components" / "meme_card.cpp"
    fonts_dir = root / "src" / "ui" / "fonts"

    src = meme_cpp.read_text(encoding="utf-8")
    m_cn = re.search(
        r"#if defined\(OPENOSC_MEME_LANG_CN\)(.*?)#else(.*?)#endif",
        src[src.index("MemeCard::evaluate"):],
        re.S,
    )
    if not m_cn:
        raise SystemExit("Could not locate CN/EN evaluate blocks in meme_card.cpp")
    cn_block, en_block = m_cn.group(1), m_cn.group(2)

    cn_heads, cn_subs, cn_banners = extract_strings(cn_block)
    en_heads, en_subs, en_banners = extract_strings(en_block)

    # Guard against unrasterized emoji
    for label, group in [
        ("CN heads", cn_heads), ("CN subs", cn_subs), ("CN banners", cn_banners),
        ("EN heads", en_heads), ("EN subs", en_subs), ("EN banners", en_banners),
    ]:
        for s in group:
            for ch in s:
                cp = ord(ch)
                if (0x2600 <= cp <= 0x27BF) or (0x1F000 <= cp <= 0x1FFFF):
                    raise SystemExit(f"FORBIDDEN EMOJI U+{cp:04X} ({ch!r}) found in {label}: {s!r}")

    cn_head_syms = non_ascii_symbols(cn_heads)
    cn_sub_syms = non_ascii_symbols(cn_subs + cn_banners)
    en_head_syms = non_ascii_symbols(en_heads)
    en_sub_syms = non_ascii_symbols(en_subs + en_banners)

    run_lv_font_conv(npx_bin, args.en_bold, args.en_head_size, en_head_syms, "openosc_meme_en_36", fonts_dir / "meme_en_36.c")
    run_lv_font_conv(npx_bin, args.en_semi, 18, en_sub_syms, "openosc_meme_en_18", fonts_dir / "meme_en_18.c")
    run_lv_font_conv(npx_bin, args.cn_bold, 34, cn_head_syms, "openosc_meme_cn_34", fonts_dir / "meme_cn_34.c")
    run_lv_font_conv(npx_bin, args.cn_semi, 18, cn_sub_syms, "openosc_meme_cn_18", fonts_dir / "meme_cn_18.c")

    w_en36, lh_en36 = parse_lvgl_font(fonts_dir / "meme_en_36.c")
    w_en18, lh_en18 = parse_lvgl_font(fonts_dir / "meme_en_18.c")
    w_cn34, lh_cn34 = parse_lvgl_font(fonts_dir / "meme_cn_34.c")
    w_cn18, lh_cn18 = parse_lvgl_font(fonts_dir / "meme_cn_18.c")

    ok = True
    ok &= verify_group("EN Headlines", en_heads, w_en36, lh_en36, 296, 90, 4)
    ok &= verify_group("EN Subtitles", en_subs, w_en18, lh_en18, 296, 24, 0)
    ok &= verify_group("EN Banners  ", en_banners, w_en18, lh_en18, 268, 24, 0)
    ok &= verify_group("CN Headlines", cn_heads, w_cn34, lh_cn34, 296, 90, 2)
    ok &= verify_group("CN Subtitles", cn_subs, w_cn18, lh_cn18, 296, 24, 0)
    ok &= verify_group("CN Banners  ", cn_banners, w_cn18, lh_cn18, 268, 24, 0)

    if not ok:
        sys.exit(1)
    print("\nALL V4 FONT GLYPH & PIXEL METRIC CHECKS PASSED!")


if __name__ == "__main__":
    main()
