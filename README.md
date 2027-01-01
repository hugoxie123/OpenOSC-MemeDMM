# OpenOSC-MemeDMM

**Funny, sarcastic, electrician-safe custom multimeter firmware (`V3 Classic` + `V4 Comment-Section 8-Meme Edition`) for the ZOYI ZT-706S & ZT-703S handheld scope-multimeters — built on top of [OpenOSC](https://github.com/bve/OpenOSC).**

[**Download Latest Release (`v4.0.0`)**](https://github.com/hugoxie123/OpenOSC-MemeDMM/releases/tag/v4.0.0) · [**Classic Release (`v3.0.0`)**](https://github.com/hugoxie123/OpenOSC-MemeDMM/releases/tag/v3.0.0) · [**Live Interactive Simulator (GitHub Pages)**](https://hugoxie123.github.io/OpenOSC-MemeDMM/) · [**All-Series Flasher Portal (17 Models)**](https://hugoxie123.github.io/ZOYI-OneClick-Flasher/) · [**中文说明 (Chinese Section)**](#-中文说明--刷机指南)

---

> [!CAUTION]
> ### Electrical Safety Disclaimer / 电气安全声明
> **OpenOSC-MemeDMM is experimental community firmware. Never rely on meme screens for live high-voltage safety verification, CAT-rated compliance checks, or certified metrology.**
> - **Hardwired Safety Rule**: Whenever `|V| >= 36 V` (AC or DC), `|I| >= 5 A` (`10A` mode), `|I| >= 400 mA` (`mA` mode), or `OL`, the firmware **automatically forces a crisp high-contrast white (`#FFFFFF`) `LIVE:` numeric readout with `AC` / `DC` indicator — even in Mode 1 (Pure Meme)**.
> - **One-Tap Pro DMM**: Press **`▼` (DOWN)** once from default Mode 0 to instantly drop into **Mode 2 (Unmodified OpenOSC Pro DMM)** for serious bench diagnostics.
> - Always disconnect probes from live circuits before connecting USB-C or flashing, verify jack placement (`10A` vs `mA` vs `V/Ω`), discharge capacitors before testing, and **never cross-flash ZT-706S and ZT-703S images**. Flash at your own risk.

---

## Honest Hardware Verification Matrix / 实机验证状态矩阵

We strictly separate **software/binary verification** from **physical hardware testing**:

| Version & Build | Software / Binary Checks | Physical Hardware Bench Status |
|---|---|---|
| **V4 · ZT-706S** (`-F1.OSC`) | Compiled, **246 host C++ assertions PASS** (123 CN + 123 EN), 0 missing glyphs / 0 px overflow, dual CRC32 & ZTK round-trip PASS | **Verified on physical ZT-706S hardware** (flashed & booted!) |
| **V4 · ZT-703S** (`-F1.OSC`) | Compiled, **246 host C++ assertions PASS**, 0 missing glyphs / 0 px overflow, dual CRC32 & ZTK round-trip PASS | **0 real-hardware flashes yet** — community bench reports welcome via [Issues](https://github.com/hugoxie123/OpenOSC-MemeDMM/issues)! |
| **V3 · ZT-706S CN** (`-F1.OSC` / `.OSC`) | Compiled, 0 missing glyphs, CRC32 & ZTK round-trip PASS | **Verified on physical ZT-706S bench** |
| **V3 · ZT-706S EN** (`-F1.OSC` / `.OSC`) | Compiled, 0 missing glyphs, CRC32 & ZTK round-trip PASS | Pending physical bench confirmation |
| **V3 · ZT-703S CN & EN** (`-F1.OSC` / `.OSC`) | Compiled, 0 missing glyphs, CRC32 & ZTK round-trip PASS | Pending physical bench confirmation |

> **No OEM Stock Binaries**: This repository and its Releases contain **only open-source firmware and open-source OpenOSC Recovery builds** (`OpenOSC-Recovery-ZT706S.ZTK` / `OpenOSC-Recovery-ZT703S.ZTK`). No ZOYI proprietary closed-source stock packages are hosted here.

---

## Live Interactive Simulator (Zero Install)

Try every V4 meme card, button press (`F1`–`F4`, `▲`, `▼`), reverse-polarity Easter egg (`±4.12 V`), `5 V USB` vs `220 V AC` dual-path strobe, Fluke 15B+ ice-blue backlight (`#00A8FF`), and Mode 0/1/2 switching right in your browser:

👉 **[https://hugoxie123.github.io/OpenOSC-MemeDMM/](https://hugoxie123.github.io/OpenOSC-MemeDMM/)** (English default + 1-click CN toggle)

---

## V4 Comment-Section 8-Meme Trigger Table (100% Deterministic, Zero RNG)

Every reading evaluates directly against OpenOSC's real SI measurement struct (`dmm::Result::primary.si`). No random RNG — touch the prop, get the exact meme every single take.

| # | Mode & Exact Threshold | EN Headline / Subtitle | CN Headline / Subtitle | Visual Theme & Safety |
|---|---|---|---|---|
| **1** | `DCV` Open (`\|V\| < 0.15 V`) | **`CLOCKING OUT!`**<br>`Shift is over. Probes refuse OT!` | **`该下班了`**<br>`工时已满，表笔拒绝加班！` | Green idle mood card |
| **2** | `DCV` `0.15 V <= \|V\| < 3.50 V` *(1.5 V AA / low cell)* | **`TAKE A GUESS`**<br>`Auto-guessing... peek the corner` | **`你猜`**<br>`Auto 自动装傻中…角落偷看真值` | Amber + `V DC · Auto` badge |
| **3** | `DCV` `3.50..4.75 V` *(18650)* or `5.35..36.0 V` *(12V/24V)*; `ACV` `1.0..36.0 V` | **`WON'T KILL YA`**<br>`Under 36V safe zone. Probably!`<br>*(Reversed DC: `PROBES BACKWARDS! (-)`)* | **`电不死人`**<br>`36V安全线内，放心大胆摸！`<br>*(反接彩蛋：`表笔捅反啦！(-)`)* | Safe green + proportional battery bar |
| **4** | **Dual-Path**:<br>① Safe **`DCV 4.75..5.35 V`** *(5 V USB)*<br>② Mains **`ACV`** `95..145` / `195..255` / `350..425 V` | **`JUST RIGHT!`**<br>5V: `5V USB spot on! Solid!`<br>AC: `120V/220V/380V mains!` | **`正好`**<br>5V: `5V刚刚好，稳得一批！`<br>AC: `110V/220V/380V 市电！` | 5V Emerald; **AC Mains = 420ms red/yellow strobe + forced white `LIVE:`** |
| **5** | `Resistance (Ω)` Open / `OL` | **`POWER OFF` / `FIRST?!`**<br>`Ohms on live volts = instant boom!` | **`你断电了吗就测!`**<br>`电阻档带电怼＝当场放烟花！` | 420ms red/amber strobe warning |
| **6** | `Continuity` Open `OL` *(also `Ω >= 100kΩ`, Diode `OL`/short)* | **`GO HOME BRO`**<br>**`YOU CAN'T FIX IT`**<br>`Dead open. Pack up your tools!` | **`回家吧`**<br>**`你修不了`**<br>`线都断透了，收拾工具撤吧` | Vivid magenta 2-line card |
| **7** | `Continuity` Beep (`< 50 Ω`) or `Resistance` (`< 10 Ω`) | **`COPPER: $6/LB!`**<br>`Pure copper! Strip it & cash out!` | **`今日铜价96/kg`**<br>`滴——纯紫铜好线！剪去卖废品吧` | Copper-gold card + real meter beep |
| **8** | `Capacitance` `>= 0.3 nF` or `OL` *(open shows `POKE A CAP!` / `怼颗电容验货`)* | **`BAD CAPACITOR!`**<br>`Golden rule: blame the cap first!` | **`电容坏了`**<br>`修板祖传秘诀：遇事不决赖电容！` | **Fluke 15B+ Ice-Blue `#00A8FF`** + dark ink `#041322` |
| **Bonus** | `10A` Idle (`\|I\| < 0.02 A`, `F3`) | **`WRONG JACK?` / `BOOM!`**<br>`Move red lead to 10A before probing!` | **`插错孔就BOOM!`**<br>`先看红表笔插10A没！` | Preserved V3 420ms fuse-guard strobe (`>=5A` forces white `LIVE:`) |

> V4 also retains all V3 safety & utility tiers: `DCV` 36–60 V (`GETTING SPICY!` / `开始麻手！`) & `>=60 V` (`SPICY DC! / HANDS OFF!` / `想见太奶？`), `ACV` abnormal/HV ranges, `10A` & `mA` current tiers (correctly scaling `fabs(result.primary.si) * 1000.0` in `mA` mode), mid-range `Ω`, good diode, `mV`, and `TEMP`.

---

## V3 Classic Highlight Table (`v3.0.0`)

Prefer the original all-around electrician-roast meter without comment-section meme overrides? Grab **`v3.0.0`**:

| Measurement Group | Tiers Covered | EN Highlights | CN Highlights |
|---|---|---|---|
| **DC Voltage (`F1`)** | 9 tiers (`<0.15 V` → `>=60 V`) + reverse-polarity Easter egg | `POKE IT!` · `IT'S DEAD!` · `AA JUICE!` · `STARVING!` · `UNLIMITED POWER!` · `FULL SEND!` · `TURBO DC!` · `GETTING SPICY!` · `SPICY DC! HANDS OFF!` | `快怼表笔！` · `彻底凉透` · `南孚附体！` · `饿得发慌` · `满血复活！` · `电瓶满格！` · `火力全开！` · `开始麻手！` · `想见太奶？` |
| **AC Voltage (`F1`)** | 7 global mains tiers (`110V` US/JP, `220–240V` CN/EU/UK/AU, `380–415V` 3-phase) | `BABY AC!` · `GHOST VOLTS?` · `120V WALL JUICE!` · `240V SPICY MAINS!` · `380V 3-PHASE!` · `TOO SPICY! STEP BACK!` | `温顺交流电` · `漏电虚电？` · `美日市电110V` · `220V 市电！` · `380V 三相电！` · `爆表！快撤！` |
| **10A & mA Current (`F3`/`F4`)** | Idle fuse alerts + load tiers + forced white `LIVE:` (`>=5A` / `>=400mA`) | `WRONG JACK? BOOM!` · `TOASTY LEADS!` · `FUSE PRAYING!` · `CHECK mA JACK!` · `MCU SIPPING!` · `RIP mA FUSE!` | `插错孔就BOOM!` · `表笔要冒烟！` · `保险丝求饶！` · `看准 mA 孔！` · `单片机喝汤` · `保险丝要炸！` |
| **Ω / Cont / Diode / Cap / mV / Temp** | Full DMM suite | `DEAD SHORT!` · `DON'T MOVE! IT'S BROKEN!` · `IT'S ALIVE!` · `MAGIC SMOKE!` · `THICC CAP!` | `直接干短了` · `完犊子！断了！` · `通了！活了！` · `彻底击穿！` · `肚量不小` |

---

## 0-to-1 Flashing Guide (ZT-706S & ZT-703S)

### Why `v4.0.0` Distributes ONLY Universal `-F1.OSC` (`OPENOSC1`)
OpenOSC `v0.24.x` normally wraps firmware inside an extra 256-byte `OPENOSC2` container around the inner `OPENOSC1` image. Older **OpenOSC `v0.22.4` Recovery** only recognizes `OPENOSC1` and throws *"Invalid image header"* if you accidentally pick an `OPENOSC2` `.OSC` file.
- **`*-F1.OSC` (`OPENOSC1` format — Universal & Only Format in `v4.0.0`)**: Outer 256-byte wrapper cleanly stripped and verified (header CRC32 + payload CRC32 + vector table). **Works identically on BOTH legacy `v0.22.4` Recovery AND newer `v0.24.x` Recovery**, so `v4.0.0` removes all redundant `OPENOSC2` files to eliminate user mistakes.
- **macOS Finder Tip (`._*` hidden files)**: Copying files onto the USB drive from macOS Finder can create AppleDouble sidecar files like `._OpenOSC-Meme-V4-EN-ZT706S-F1.OSC`. **Do NOT select any `._*` entry in OpenOSC Recovery** (or run `dot_clean /Volumes/<DRIVE>` before ejecting).

### Critical Model Isolation Warning
> [!WARNING]
> **NEVER cross-flash `ZT-706S` and `ZT-703S` files!**
> - **ZT-706S**: Board ID `0x37303653`, Recovery key `O706EF91`, Power pin `PA6`, `F1` cycles **`DCV → ACV → AC V.F.C.`**.
> - **ZT-703S**: Board ID `0x37303353`, Recovery key `OSC7EF91`, Power pin `PC10`, `F1` cycles **`DCV ↔ ACV`** (**no `AC V.F.C.`**).

### Step 1: Install OpenOSC Recovery (Once on Stock Meters)
*(Skip straight to Step 2 if your meter already has OpenOSC `v0.22.4` or `v0.24.x` Recovery installed.)*
1. Power the meter **completely OFF** and disconnect all test leads.
2. Connect USB-C to your computer, then **hold `F1` + short-press `POWER` (`REL`)** to enter the factory USB bootloader.
3. Copy your model's Recovery file (`OpenOSC-Recovery-ZT706S.ZTK` **or** `OpenOSC-Recovery-ZT703S.ZTK`) to the **root** of the USB drive.
4. Safely eject the USB drive and let the meter finish flashing and reboot/shut down.

### Step 2: Flash `-F1.OSC` & Enable 5-Second PC-Free EN/CN Switching
1. Power the meter **OFF**, then **hold `F2` + short-press `POWER` (`REL`)** to enter **OpenOSC Recovery**.
2. Connect USB-C and copy **BOTH** `-F1.OSC` files for your model into **`/openosc/UPDATE/`**:
   - ZT-706S: `OpenOSC-Meme-V4-EN-ZT706S-F1.OSC` + `OpenOSC-Meme-V4-CN-ZT706S-F1.OSC`
   - ZT-703S: `OpenOSC-Meme-V4-EN-ZT703S-F1.OSC` + `OpenOSC-Meme-V4-CN-ZT703S-F1.OSC`
3. Safely eject USB. On the meter, select **Update Firmware** → pick either `EN` or `CN` → **Confirm**.
4. **IMPORTANT**: When prompted **`DELETE UPDATE FILE?`**, choose **`NO`**!
5. Select **Start Application**.
6. **Switch EN ↔ CN anywhere in 5 seconds without a PC**: Power OFF → hold **`F2` + `POWER`** → **Update Firmware** → pick the other `-F1.OSC` → choose **`NO`** again → **Start Application**.

### Controls in DMM Mode
- If the meter boots into Oscilloscope mode, short-press **`MODE`** to switch to Multimeter (DMM).
- **`▲` (UP)**: Toggle **Mode 0 (Rich + Live)** ↔ **Mode 1 (Pure Meme)** *(hazardous readings always force white `LIVE:`)*.
- **`▼` (DOWN)**: Jump directly from Mode 0 to **Mode 2 (Normal Pro DMM)** (press again to cycle back).
- **`HOLD/SAVE`**: Short press freezes reading (`HOLD:`); long press saves a PNG screenshot to internal storage.

### Rollback to Official Stock Firmware Anytime
Power OFF → hold **`F1` + `POWER`** → copy your official ZOYI stock `.ZTK` file (for your exact model) to the USB drive root → safely eject. Your meter returns to 100% stock firmware.

---

## License, Corresponding Source & Reproducible Build (GNU GPL v3.0)

This project is derived from **[bve/OpenOSC](https://github.com/bve/OpenOSC)** and is distributed under the **GNU General Public License v3.0 (`GPL-3.0`)** — see [LICENSE](LICENSE).

### Full Corresponding Source
All binaries in `v3.0.0` and `v4.0.0` are built from upstream OpenOSC commit **`8c4070a9204c662a9cbd4d21b8dc157310266bdf`** ([browse upstream tree](https://github.com/bve/OpenOSC/tree/8c4070a9204c662a9cbd4d21b8dc157310266bdf)) plus the source overlay in this repository:
- [`patches/openosc-v4.patch`](patches/openosc-v4.patch) — minimal 11-file integration diff (+103/-5 lines) against `bve/OpenOSC@8c4070a9`
- [`src/include/openosc/ui/components/meme_card.hpp`](src/include/openosc/ui/components/meme_card.hpp) — `MemeCard` component header
- [`src/ui/components/meme_card.cpp`](src/ui/components/meme_card.cpp) — V4 deterministic evaluation engine & LVGL 3-zone card renderer
- [`scripts/build_v4_fonts.py`](scripts/build_v4_fonts.py) — subset LVGL font generator & 0-missing-glyph / 0-px-overflow checker
- [`scripts/verify_v4_release.py`](scripts/verify_v4_release.py) — `OPENOSC2` / `OPENOSC1 (-F1)` dual CRC32 & `.ZTK` round-trip verifier

### Rebuild V4 From Source
```bash
# 1. Clone upstream bve/OpenOSC at the exact base commit
git clone https://github.com/bve/OpenOSC.git openosc-build
cd openosc-build
git checkout 8c4070a9204c662a9cbd4d21b8dc157310266bdf

# 2. Apply the OpenOSC-MemeDMM V4 patch & copy component sources
git apply /path/to/OpenOSC-MemeDMM/patches/openosc-v4.patch
cp /path/to/OpenOSC-MemeDMM/src/include/openosc/ui/components/meme_card.hpp include/openosc/ui/components/
cp /path/to/OpenOSC-MemeDMM/src/ui/components/meme_card.cpp src/ui/components/

# 3. Generate subset LVGL fonts (requires Node.js for npx lv_font_conv & local TTF fonts)
python3 /path/to/OpenOSC-MemeDMM/scripts/build_v4_fonts.py \
  --openosc-root . \
  --en-bold /path/to/BoldLatin.ttf \
  --en-semi /path/to/SemiBoldLatin.ttf \
  --cn-bold /path/to/NotoSansSC-Bold.ttf \
  --cn-semi /path/to/NotoSansSC-SemiBold.ttf

# 4. Build all 6 PlatformIO targets (4 applications + 2 recoveries)
pio run -e zt706s_meme_cn -e zt706s_meme_en -e zt703s_meme_cn -e zt703s_meme_en -e zt706s_recovery -e recovery

# 5. Verify CRC32, strip universal -F1.OSC images, verify ZTK round-trips & emit SHA256SUMS.txt
python3 /path/to/OpenOSC-MemeDMM/scripts/verify_v4_release.py --openosc-root .
```

*(Note: V3 was iteratively evolved in-place into V4 on the same base commit `8c4070a9`; V3 release binaries remain archived in [`v3.0.0`](https://github.com/hugoxie123/OpenOSC-MemeDMM/releases/tag/v3.0.0) for users who prefer the classic tier set.)*

---

## 中文说明 & 刷机指南

**OpenOSC-MemeDMM** 是基于开源固件 **[bve/OpenOSC](https://github.com/bve/OpenOSC)**（GNU GPL v3.0，基线提交 `8c4070a9`）二次开发的 **ZT-706S / ZT-703S 搞笑万用表固件**，提供 **V3 经典全能吐槽版** 与 **V4 评论区 8 大神梗版**（中/英双语独立编译，内置子集字库，无需额外字库包）。

- **在线交互预览**：直接点开 [GitHub Pages 交互仿真器](https://hugoxie123.github.io/OpenOSC-MemeDMM/)（支持一键切中文），免刷机体验全部 8 大神梗、冰蓝背光 `#00A8FF`、反接彩蛋与三模式切换。
- **`v4.0.0` 仅保留新老通吃的 `-F1.OSC`（`OPENOSC1` 通用格式）**：已清除所有冗余 `OPENOSC2` 包，从源头杜绝旧版 `v0.22.4` 中文 Recovery 误选报“镜像头无效”，同时兼容 `v0.22.4` 与 `v0.24.x` Recovery，已装 OpenOSC 的机器 5 秒直刷。
- **macOS 用户提醒**：通过 Mac 访达拖文件到万用表 U 盘可能会生成 `._OpenOSC-...` 隐藏垃圾文件；在 Recovery 列表里**切勿选中 `._*` 开头的文件**（弹出前也可用 `dot_clean` 清理）。
- **5 秒免电脑切换中英文**：在 OpenOSC Recovery（关机按住 `F2` + 电源）中，把同机型的 CN 和 EN 两个 `-F1.OSC` 同时拷入 `/openosc/UPDATE/`；刷完弹窗询问 **`是否删除更新文件？ / DELETE UPDATE FILE?`** 时务必选 **`否 / NO`**，之后随时开机进 Recovery 秒切中英。
- **严禁混刷**：**ZT-706S** 与 **ZT-703S** 硬件引脚和密钥不同，绝对不可交叉混刷；另注意 **ZT-703S 的 `F1` 键仅在 `DCV ↔ ACV` 间切换（无 `AC V.F.C.`）**。
- **随时回退原厂**：关机按住 **`F1` + 电源** 进原厂 USB 模式，拷入官方原厂 `.ZTK` 即可恢复出厂固件。
- **安全与诚实状态声明**：凡遇 `|V| >= 36V`、`10A` 档 `>= 5A`、`mA` 档 `>= 400mA` 或 `OL`，即使在纯梗 Mode 1 也强制纯白高亮显示真实 `LIVE:` 读数；按 `▼` 一键切回 Mode 2 原版专业万用表。当前 **`V4 ZT-706S`（`-F1.OSC`）与 `V3 ZT-706S CN` 均已实机刷入成功**；**`V4 ZT-703S` 与 `V3 ZT-703S / EN` 均已通过编译、246 项宿主单测与双 CRC32/ZTK 校验，仍待实机首刷反馈**，欢迎在 Issues 汇报实测结果！

---

## Related Open-Source Projects & Credits

- **[bve/OpenOSC](https://github.com/bve/OpenOSC)** — The awesome upstream open-source firmware for ZOYI ZT-703S / ZT-706S that makes this project possible.
- **[hugoxie123/ZOYI-Lab](https://github.com/hugoxie123/ZOYI-Lab)** — Community BYOF open-source extensions (`OpenR` dual-boot for ZT-R01/ZT-R02 thermal multimeters & `OpenLCR` for ZT-DQ01/ZT-DQ02 LCR meters) + zero-install Web Serial lab.
- **[hugoxie123/ZOYI-ZT-R01-DOOM](https://github.com/hugoxie123/ZOYI-ZT-R01-DOOM)** — Playable DOOM ported to the ZOYI ZT-R01 thermal multimeter.
