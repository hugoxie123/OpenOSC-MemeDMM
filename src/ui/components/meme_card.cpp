#include "openosc/ui/components/meme_card.hpp"
#include "openosc/ui/fonts.hpp"
#include "openosc/ui/format/meter.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace openosc::ui {
namespace {
#if defined(OPENOSC_MEME_LANG_CN)
constexpr const lv_font_t *HeadlineFont = &openosc_meme_cn_34;
constexpr const lv_font_t *SubFont = &openosc_meme_cn_18;
constexpr int HeadlineLineSpace = 2;
constexpr int PureSubtitleY = 139;
#else
constexpr const lv_font_t *HeadlineFont = &openosc_meme_en_36;
constexpr const lv_font_t *SubFont = &openosc_meme_en_18;
constexpr int HeadlineLineSpace = 4;
constexpr int PureSubtitleY = 141;
#endif

enum Mood : uint8_t {
    Idle = 0,
    SataGreen,      // Photo 0: 该下班了 (Green SATA multimeter vibe)
    FlukeAmber,     // Photo 7: 你猜 (Fluke 15B+ V DC Auto amber/gold)
    FullPower,      // Photo 2: 电不死人 (Safe <36V neon green)
    UsbOk,          // Photo 3 (safe 5V USB path): 正好 (Emerald/mint)
    CopperGold,     // Photo 1: 今日铜价96/kg (Copper-gold card)
    IceBlueCap,     // Photo 4: 电容坏了 (Fluke 15B+ #00A8FF ice-blue backlight)
    OhmWarnFlash,   // Photo 5: 你断电了吗就测! (Red-amber flashing warning card)
    Broken,         // Photo 6: 回家吧 / 你修不了 (Vivid magenta/purple)
    SpicyOrange,    // 36-60V DC / 36-95V AC / odd AC mains
    DangerFlash,    // Photo 3 (AC mains 正好) + HV / 10A / mA fuse alerts (420ms red/yellow flash)
    Dead,           // Heavy load / hot temp
    Starving,       // Medium 10A draw
    ShortWarn,      // Diode breakdown
    Resist,         // Normal resistor / mA active / mV signal / cold temp
};

struct Palette {
    uint32_t border;
    uint32_t cardBg;
    uint32_t badgeBg;
    uint32_t badgeText;
    uint32_t headText;
    uint32_t subText;
    uint32_t barFill;
    uint32_t liveText;
};

Palette paletteFor(uint8_t mood, bool flashPhase) {
    switch (Mood(mood)) {
    case Idle:
        return {0x38BDF8, 0x0A1524, 0x0E243B, 0x7DD3FC, 0xF0F9FF, 0xBAE6FD, 0x38BDF8, 0x94A3B8};
    case SataGreen:
        return {0x10B981, 0x062016, 0x0B3826, 0x6EE7B7, 0xA7F3D0, 0xD1FAE5, 0x10B981, 0x6EE7B7};
    case FlukeAmber:
        return {0xF59E0B, 0x1F1606, 0x382709, 0xFDE047, 0xFEF08A, 0xFDE68A, 0xF59E0B, 0xCBD5E1};
    case FullPower:
        return {0x22C55E, 0x072013, 0x0D3821, 0x86EFAC, 0x4ADE80, 0xDCFCE7, 0x22C55E, 0x94A3B8};
    case UsbOk:
        return {0x34D399, 0x06201A, 0x0B382D, 0xA7F3D0, 0x6EE7B7, 0xD1FAE5, 0x34D399, 0x94A3B8};
    case CopperGold:
        return {0xEA8C2A, 0x241306, 0x452208, 0xFDBA74, 0xFCD34D, 0xFED7AA, 0xEA8C2A, 0xFDBA74};
    case IceBlueCap:
        // Fluke 15B+ glowing ice-blue backlight (#00A8FF) with crisp dark LCD ink
        return {0xE0F2FE, 0x00A8FF, 0x0077C2, 0xFFFFFF, 0x041322, 0x062038, 0x0077C2, 0x041322};
    case OhmWarnFlash:
        if (!flashPhase)
            return {0xEF4444, 0x2A0B0B, 0xB91C1C, 0xFEF08A, 0xFFFFFF, 0xFDE68A, 0xEF4444, 0xCBD5E1};
        return {0xF59E0B, 0x311805, 0xF59E0B, 0x1A0B00, 0xFDE68A, 0xFFFFFF, 0xF59E0B, 0xFEF3C7};
    case Broken:
        return {0xE879F9, 0x210B26, 0x3A1244, 0xF5D0FE, 0xF5D0FE, 0xFAE8FF, 0xE879F9, 0xCBD5E1};
    case SpicyOrange:
        return {0xF97316, 0x261105, 0x431D08, 0xFDBA74, 0xFB923C, 0xFFEDD5, 0xF97316, 0x94A3B8};
    case DangerFlash:
        if (!flashPhase)
            return {0xEF4444, 0x2B090C, 0xDC2626, 0xFEF08A, 0xFFFFFF, 0xFDE047, 0xEF4444, 0xCBD5E1};
        return {0xFACC15, 0x3B1208, 0xFACC15, 0x1C0A00, 0xFEF08A, 0xFFFFFF, 0xFACC15, 0xFEF08A};
    case Dead:
        return {0xEF4444, 0x220B0E, 0x3B1218, 0xFCA5A5, 0xFCA5A5, 0xFECACA, 0xEF4444, 0x94A3B8};
    case Starving:
        return {0xF59E0B, 0x221506, 0x3A2308, 0xFDE047, 0xFDE047, 0xFEF08A, 0xF59E0B, 0x94A3B8};
    case ShortWarn:
        return {0xFACC15, 0x241B05, 0x3D2E08, 0xFEF08A, 0xFEF08A, 0xFEF9C3, 0xFACC15, 0xCBD5E1};
    case Resist:
        return {0x60A5FA, 0x0B1528, 0x152749, 0x93C5FD, 0x93C5FD, 0xDBEAFE, 0x60A5FA, 0x94A3B8};
    }
    return {0x38BDF8, 0x0A1524, 0x0E243B, 0x7DD3FC, 0xF0F9FF, 0xBAE6FD, 0x38BDF8, 0x94A3B8};
}
} // namespace

// OpenOSC Meme V4 — Deterministic 8-Meme Comment-Section Tribute Edition (zero RNG).
// Verified SI units (src/data/units.cpp & src/measurement/dmm/decoder.cpp):
// - VoltageDc / VoltageAc / MillivoltsDc / MillivoltsAc: result.primary.si is in Volts (V)
// - CurrentDc / CurrentAc / MilliampsDc / MilliampsAc / CurrentLoop: result.primary.si is in Amps (A)
//   (so mA = fabs(si) * 1000.0)
// - Resistance / Continuity: Ohms; Capacitance: Farads (0.3 nF = 3e-10 F); Temperature: Celsius.
MemeCard::State MemeCard::evaluate(dmm::Function function, const dmm::Result &result, DataStatus status) {
    using F = dmm::Function;
    const bool hasReading = status != DataStatus::NoData && result.primary.valid();
    const bool overload = status != DataStatus::NoData && result.primary.status == DataStatus::Overload;
    const double signedVal = hasReading ? result.primary.si : 0.0;
    const double value = std::fabs(signedVal);
    State s{};

#if defined(OPENOSC_MEME_LANG_CN)
    switch (function) {
    case F::VoltageDc: {
        if (overload || value >= 60.0) {
            s.battery = true;
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, "HV DC!");
            s.headline = "想见太奶？";
            s.subtitle = "直流高压！立刻松手！";
        } else if (!hasReading || value < 0.15) {
            // Meme #1 (Photo 0): SATA Green — 该下班了
            s.mood = SataGreen;
            s.banner = "[ V DC ]  下班打卡";
            s.headline = "该下班了";
            s.subtitle = "工时已满，表笔拒绝加班！";
        } else if (value < 3.50) {
            // Meme #2 (Photo 7): Fluke 15B+ V DC Auto — 你猜
            s.mood = FlukeAmber;
            s.banner = "V DC · Auto";
            s.headline = "你猜";
            s.subtitle = "Auto 自动装傻中…角落偷看真值";
        } else if (value < 4.75) {
            // Meme #3 (Photo 2): Safe DC (full 18650) — 电不死人
            s.battery = true;
            s.mood = FullPower;
            s.battPct = std::clamp(int(70.0 + (value - 3.50) * 30.0 / 0.70), 70, 100);
            std::snprintf(s.battTag, sizeof s.battTag, "18650 OK");
            s.headline = "电不死人";
            s.subtitle = "36V安全线内，放心大胆摸！";
        } else if (value <= 5.35) {
            // Meme #4 (Photo 3, safe desktop 5V USB path): 正好
            s.mood = UsbOk;
            s.banner = "[ 5V USB ]  V DC";
            s.headline = "正好";
            s.subtitle = "5V刚刚好，稳得一批！";
        } else if (value < 36.0) {
            // Meme #3 (Photo 2): Safe DC (12V / 24V) — 电不死人
            s.battery = true;
            s.mood = FullPower;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, value < 15.5 ? "12V OK" : "24V OK");
            s.headline = "电不死人";
            s.subtitle = "36V安全线内，放心大胆摸！";
        } else {
            s.battery = true;
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, "HV 48V");
            s.headline = "开始麻手！";
            s.subtitle = "超安全电压，手别抖！";
        }
        if (hasReading && !overload && signedVal <= -0.15 && value < 36.0)
            s.subtitle = "表笔捅反啦！(-)";
        return s;
    }
    case F::VoltageAc: {
        if (overload || value >= 425.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  爆表危险";
            s.headline = "爆表！快撤！";
            s.subtitle = "超高压警报！别玩命！";
        } else if (!hasReading || value < 1.0) {
            s.mood = Idle;
            s.banner = "[ AC~ ]  待测交流";
            s.headline = "快怼表笔！";
            s.subtitle = "等交流电呢大哥";
        } else if (value < 36.0) {
            // Meme #3 (Photo 2): Safe AC <36V — 电不死人
            s.mood = FullPower;
            s.banner = "[ AC~ ]  安全低压";
            s.headline = "电不死人";
            s.subtitle = "36V安全线内，放心大胆摸！";
        } else if (value < 95.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  漏电虚电?";
            s.headline = "漏电虚电？";
            s.subtitle = "麻手警告！快查地线！";
        } else if (value <= 145.0) {
            // Meme #4 (Photo 3): 110/120V mains — 正好
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  110V市电";
            s.headline = "正好";
            s.subtitle = "110V 市电！带电手别抖！";
        } else if (value < 195.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  异常电压";
            s.headline = "电压不对劲！";
            s.subtitle = "非标准市电，小心异常！";
        } else if (value <= 255.0) {
            // Meme #4 (Photo 3): 220/240V mains — 正好
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  220V市电";
            s.headline = "正好";
            s.subtitle = "220V 市电！一碰见太奶！";
        } else if (value < 350.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  异常高压";
            s.headline = "电压偏高！";
            s.subtitle = "非标准高压，注意绝缘！";
        } else {
            // Meme #4 (Photo 3): 380V 3-phase (350..425V) — 正好
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  380V三相";
            s.headline = "正好";
            s.subtitle = "380V 三相电！保命第一！";
        }
        return s;
    }
    case F::CurrentDc:
    case F::CurrentAc: {
        const bool isAc = (function == F::CurrentAc);
        if (overload || value >= 9.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  10A 红线  [ ! ]";
            s.headline = "保险丝求饶！";
            s.subtitle = "逼近10A极限！快断电！";
        } else if (!hasReading || value < 0.02) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.banner = "[ ! ]  插孔自检  [ ! ]";
            s.headline = "插错孔就BOOM!";
            s.subtitle = "先看红表笔插10A没！";
        } else if (value < 1.0) {
            s.mood = FullPower;
            s.banner = isAc ? "[ A AC~ ]  小负载" : "[ A DC ]  小负载";
            s.headline = "稳稳通电！";
            s.subtitle = "小电流，毛毛雨啦";
        } else if (value < 5.0) {
            s.mood = Starving;
            s.banner = isAc ? "[ A AC~ ]  大功率" : "[ A DC ]  大功率";
            s.headline = "猛男电流！";
            s.subtitle = "功率拉满，线有点温";
        } else {
            s.mood = Dead;
            s.safetyForceLive = true;
            s.banner = isAc ? "[ ! ]  高负载发热 AC" : "[ ! ]  高负载发热 DC";
            s.headline = "表笔要冒烟！";
            s.subtitle = "高负载！测完赶紧撤！";
        }
        return s;
    }
    case F::MilliampsDc:
    case F::MilliampsAc:
    case F::CurrentLoop: {
        const bool isAc = (function == F::MilliampsAc);
        const double ma = value * 1000.0;
        if (overload || ma >= 400.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  熔断预警";
            s.headline = "保险丝要炸！";
            s.subtitle = "超400mA快换10A孔！";
        } else if (!hasReading || ma < 0.5) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.banner = "[ ! ]  mA 孔自检";
            s.headline = "看准 mA 孔！";
            s.subtitle = "别一捅把保险丝干废";
        } else if (ma < 50.0) {
            s.mood = FullPower;
            s.banner = isAc ? "[ mA AC~ ]  微电流" : "[ mA DC ]  微电流";
            s.headline = "单片机喝汤";
            s.subtitle = "精准微电流，稳得很";
        } else {
            s.mood = Resist;
            s.banner = isAc ? "[ mA AC~ ]  正常吃电" : "[ mA DC ]  正常吃电";
            s.headline = "干活挺带劲";
            s.subtitle = "板子正常吃电中";
        }
        return s;
    }
    case F::Resistance:
        if (overload || !hasReading) {
            // Meme #5 (Photo 5): Fluke 15B+ Ω open — 你断电了吗就测!
            s.mood = OhmWarnFlash;
            s.flashing = true;
            s.banner = "[ ! ]  Ω 电阻档自检";
            s.headline = "你断电了吗就测!";
            s.subtitle = "电阻档带电怼＝当场放烟花！";
        } else if (value < 10.0) {
            // Meme #7 (Photo 1): Copper wire low resistance — 今日铜价96/kg
            s.mood = CopperGold;
            s.banner = "[ Ω ]  纯紫铜低阻";
            s.headline = "今日铜价96/kg";
            s.subtitle = "滴——纯紫铜好线！剪去卖废品吧";
        } else if (value >= 100000.0) {
            // Meme #6 (Photo 6): High-Z >= 100kΩ — 回家吧 / 你修不了
            s.mood = Broken;
            s.banner = "[ Ω ]  高阻断路";
            s.headline = "回家吧\n你修不了";
            s.subtitle = "线都断透了，收拾工具撤吧";
        } else {
            s.mood = Resist;
            s.banner = "[ Ω ]  电阻档";
            s.headline = "有点阻力";
            s.subtitle = "勉强算个正经电阻";
        }
        return s;
    case F::Continuity:
        if (hasReading && !overload && value < 50.0) {
            // Meme #7 (Photo 1): Continuity beep <50Ω — 今日铜价96/kg
            s.mood = CopperGold;
            s.banner = "[=========]  导通!";
            s.headline = "今日铜价96/kg";
            s.subtitle = "滴——纯紫铜好线！剪去卖废品吧";
        } else {
            // Meme #6 (Photo 6): Continuity open — 回家吧 / 你修不了
            s.mood = Broken;
            s.banner = "[=== X ===]  断路";
            s.headline = "回家吧\n你修不了";
            s.subtitle = "线都断透了，收拾工具撤吧";
        }
        return s;
    case F::Diode:
        if (overload || !hasReading || value > 3.0) {
            // Meme #6 (Photo 6): Diode open / reversed
            s.mood = Broken;
            s.banner = "[ ->|- ]  二极管开路";
            s.headline = "回家吧\n你修不了";
            s.subtitle = "反偏开路，反过来捅试试";
        } else if (value < 0.05) {
            // Meme #6 (Photo 6): Diode shorted 0.00V
            s.mood = ShortWarn;
            s.banner = "[ ->|- ]  二极管击穿";
            s.headline = "回家吧\n你修不了";
            s.subtitle = "彻底击穿0.00V，换管子吧";
        } else {
            s.mood = FullPower;
            s.banner = "[ ->|- ]  二极管";
            s.headline = "丝滑导通";
            s.subtitle = "好管子，没白买！";
        }
        return s;
    case F::Capacitance:
        if (overload || (hasReading && value >= 3e-10)) {
            // Meme #8 (Photo 4): Fluke 15B+ Ice-Blue Backlight (#00A8FF) — 电容坏了
            s.mood = IceBlueCap;
            s.banner = "[ -||- ]  电容检测";
            s.headline = "电容坏了";
            s.subtitle = "修板祖传秘诀：遇事不决赖电容！";
        } else {
            s.mood = Idle;
            s.banner = "[ -||- ]  电容档";
            s.headline = "怼颗电容验货";
            s.subtitle = "测前先放电，碰一下立刻出梗";
        }
        return s;
    case F::MillivoltsDc:
    case F::MillivoltsAc:
        s.banner = (function == F::MillivoltsAc) ? "[ mV AC~ ]  毫伏档" : "[ mV DC ]  毫伏档";
        if (overload || (hasReading && value >= 0.005)) {
            s.mood = Resist;
            s.headline = "一丝微电";
            s.subtitle = "像极了月底的余额";
        } else {
            s.mood = Idle;
            s.headline = "蚊子腿电压";
            s.subtitle = "拿放大镜都找不着";
        }
        return s;
    case F::Temperature:
        s.banner = "[ TEMP ]  测温档";
        if (overload || !hasReading) {
            s.mood = Idle;
            s.headline = "快怼表笔！";
            s.subtitle = "测点冷的或热的";
        } else if (signedVal < 10.0) {
            s.mood = Resist;
            s.headline = "冻手冻脚";
            s.subtitle = "冷得直打哆嗦";
        } else if (signedVal < 50.0) {
            s.mood = FullPower;
            s.headline = "舒舒服服";
            s.subtitle = "室温刚刚好";
        } else {
            s.mood = Dead;
            s.headline = "烫手警告！";
            s.subtitle = "小心烫成铁板烧！";
        }
        return s;
    default:
        s.mood = SataGreen;
        s.banner = "[ DMM ]  就绪";
        s.headline = "该下班了";
        s.subtitle = "工时已满，表笔拒绝加班！";
        return s;
    }
#else
    switch (function) {
    case F::VoltageDc: {
        if (overload || value >= 60.0) {
            s.battery = true;
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, "HV DC!");
            s.headline = "SPICY DC!\nHANDS OFF!";
            s.subtitle = "High DC bites hard! Careful!";
        } else if (!hasReading || value < 0.15) {
            // Meme #1 (Photo 0): SATA Green — CLOCKING OUT!
            s.mood = SataGreen;
            s.banner = "[ V DC ]  SHIFT OVER";
            s.headline = "CLOCKING OUT!";
            s.subtitle = "Shift is over. Probes refuse OT!";
        } else if (value < 3.50) {
            // Meme #2 (Photo 7): Fluke 15B+ V DC Auto — TAKE A GUESS
            s.mood = FlukeAmber;
            s.banner = "V DC · Auto";
            s.headline = "TAKE A GUESS";
            s.subtitle = "Auto-guessing... peek the corner";
        } else if (value < 4.75) {
            // Meme #3 (Photo 2): Safe DC (full 18650) — WON'T KILL YA
            s.battery = true;
            s.mood = FullPower;
            s.battPct = std::clamp(int(70.0 + (value - 3.50) * 30.0 / 0.70), 70, 100);
            std::snprintf(s.battTag, sizeof s.battTag, "18650 OK");
            s.headline = "WON'T KILL YA";
            s.subtitle = "Under 36V safe zone. Probably!";
        } else if (value <= 5.35) {
            // Meme #4 (Photo 3, safe desktop 5V USB path): JUST RIGHT!
            s.mood = UsbOk;
            s.banner = "[ 5V USB ]  V DC";
            s.headline = "JUST RIGHT!";
            s.subtitle = "5V USB spot on! Solid!";
        } else if (value < 36.0) {
            // Meme #3 (Photo 2): Safe DC (12V / 24V) — WON'T KILL YA
            s.battery = true;
            s.mood = FullPower;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, value < 15.5 ? "12V OK" : "24V OK");
            s.headline = "WON'T KILL YA";
            s.subtitle = "Under 36V safe zone. Probably!";
        } else {
            s.battery = true;
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.battPct = 100;
            std::snprintf(s.battTag, sizeof s.battTag, "HV 48V");
            s.headline = "GETTING SPICY!";
            s.subtitle = "Over 36V! Keep fingers dry";
        }
        if (hasReading && !overload && signedVal <= -0.15 && value < 36.0)
            s.subtitle = "PROBES BACKWARDS! (-)";
        return s;
    }
    case F::VoltageAc: {
        if (overload || value >= 425.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  DANGER HV";
            s.headline = "TOO SPICY!\nSTEP BACK!";
            s.subtitle = "Extreme HV! Check CAT rating!";
        } else if (!hasReading || value < 1.0) {
            s.mood = Idle;
            s.banner = "[ AC~ ]  IDLE";
            s.headline = "POKE IT!";
            s.subtitle = "Waiting for AC voltage...";
        } else if (value < 36.0) {
            // Meme #3 (Photo 2): Safe AC <36V — WON'T KILL YA
            s.mood = FullPower;
            s.banner = "[ AC~ ]  SAFE LOW";
            s.headline = "WON'T KILL YA";
            s.subtitle = "Under 36V safe zone. Probably!";
        } else if (value < 95.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  LEAKY AC?";
            s.headline = "GHOST VOLTS?";
            s.subtitle = "Weird AC! Check your ground!";
        } else if (value <= 145.0) {
            // Meme #4 (Photo 3): 110/120V mains — JUST RIGHT!
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  120V MAINS";
            s.headline = "JUST RIGHT!";
            s.subtitle = "120V mains! Don't touch!";
        } else if (value < 195.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  ODD VOLTS";
            s.headline = "WEIRD MAINS!";
            s.subtitle = "Odd AC voltage! Stay back!";
        } else if (value <= 255.0) {
            // Meme #4 (Photo 3): 220/240V mains — JUST RIGHT!
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  220V MAINS";
            s.headline = "JUST RIGHT!";
            s.subtitle = "220V mains! Respect the wall!";
        } else if (value < 350.0) {
            s.mood = SpicyOrange;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  HIGH VOLTS";
            s.headline = "OVERVOLT AC!";
            s.subtitle = "Weird high AC! Be careful!";
        } else {
            // Meme #4 (Photo 3): 380V 3-phase (350..425V) — JUST RIGHT!
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[HV] V AC  380V 3-PH";
            s.headline = "JUST RIGHT!";
            s.subtitle = "380V 3-phase! Stay sharp!";
        }
        return s;
    }
    case F::CurrentDc:
    case F::CurrentAc: {
        const bool isAc = (function == F::CurrentAc);
        if (overload || value >= 9.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  10A MAX  [ ! ]";
            s.headline = "FUSE PRAYING!";
            s.subtitle = "10A MAX! Pull probes NOW!";
        } else if (!hasReading || value < 0.02) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.banner = "[ ! ]  FUSE ALERT  [ ! ]";
            s.headline = "WRONG JACK?\nBOOM!";
            s.subtitle = "Check 10A jack before poking!";
        } else if (value < 1.0) {
            s.mood = FullPower;
            s.banner = isAc ? "[ A AC~ ]  LIGHT LOAD" : "[ A DC ]  LIGHT LOAD";
            s.headline = "JUICE FLOWING!";
            s.subtitle = "Smooth & steady current";
        } else if (value < 5.0) {
            s.mood = Starving;
            s.banner = isAc ? "[ A AC~ ]  POWER DRAW" : "[ A DC ]  POWER DRAW";
            s.headline = "SERIOUS AMPS!";
            s.subtitle = "Things are warming up!";
        } else {
            s.mood = Dead;
            s.safetyForceLive = true;
            s.banner = isAc ? "[ ! ]  HOT LEADS AC" : "[ ! ]  HOT LEADS DC";
            s.headline = "TOASTY LEADS!";
            s.subtitle = "5A+! Don't hold too long!";
        }
        return s;
    }
    case F::MilliampsDc:
    case F::MilliampsAc:
    case F::CurrentLoop: {
        const bool isAc = (function == F::MilliampsAc);
        const double ma = value * 1000.0;
        if (overload || ma >= 400.0) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.safetyForceLive = true;
            s.banner = "[ ! ]  FUSE DANGER";
            s.headline = "RIP mA FUSE!";
            s.subtitle = "400mA+! Switch to 10A jack!";
        } else if (!hasReading || ma < 0.5) {
            s.mood = DangerFlash;
            s.flashing = true;
            s.banner = "[ ! ]  mA JACK?";
            s.headline = "CHECK mA\nJACK!";
            s.subtitle = "Don't fry the 600mA fuse!";
        } else if (ma < 50.0) {
            s.mood = FullPower;
            s.banner = isAc ? "[ mA AC~ ]  MICRO DRAW" : "[ mA DC ]  MICRO DRAW";
            s.headline = "MCU SIPPING!";
            s.subtitle = "Clean low-current draw";
        } else {
            s.mood = Resist;
            s.banner = isAc ? "[ mA AC~ ]  ACTIVE LOAD" : "[ mA DC ]  ACTIVE LOAD";
            s.headline = "HEALTHY\nDRAW!";
            s.subtitle = "Circuit is alive & hungry";
        }
        return s;
    }
    case F::Resistance:
        if (overload || !hasReading) {
            // Meme #5 (Photo 5): Fluke 15B+ Ω open — POWER OFF FIRST?!
            s.mood = OhmWarnFlash;
            s.flashing = true;
            s.banner = "[ ! ]  OHM SAFETY";
            s.headline = "POWER OFF\nFIRST?!";
            s.subtitle = "Ohms on live volts = instant boom!";
        } else if (value < 10.0) {
            // Meme #7 (Photo 1): Copper wire low resistance — COPPER: $6/LB!
            s.mood = CopperGold;
            s.banner = "[ OHM ]  PURE COPPER";
            s.headline = "COPPER: $6/LB!";
            s.subtitle = "Pure copper! Strip it & cash out!";
        } else if (value >= 100000.0) {
            // Meme #6 (Photo 6): High-Z >= 100kΩ — GO HOME BRO / YOU CAN'T FIX IT
            s.mood = Broken;
            s.banner = "[ OHM ]  HIGH-Z OPEN";
            s.headline = "GO HOME BRO\nYOU CAN'T FIX IT";
            s.subtitle = "Dead open. Pack up your tools!";
        } else {
            s.mood = Resist;
            s.banner = "[ OHM ]  RESISTANCE";
            s.headline = "RESISTING!";
            s.subtitle = "Stop resisting! (Ohm)";
        }
        return s;
    case F::Continuity:
        if (hasReading && !overload && value < 50.0) {
            // Meme #7 (Photo 1): Continuity beep <50Ω — COPPER: $6/LB!
            s.mood = CopperGold;
            s.banner = "[===========]  BEEP!";
            s.headline = "COPPER: $6/LB!";
            s.subtitle = "Pure copper! Strip it & cash out!";
        } else {
            // Meme #6 (Photo 6): Continuity open — GO HOME BRO / YOU CAN'T FIX IT
            s.mood = Broken;
            s.banner = "[===  X  ===]  OPEN";
            s.headline = "GO HOME BRO\nYOU CAN'T FIX IT";
            s.subtitle = "Dead open. Pack up your tools!";
        }
        return s;
    case F::Diode:
        if (overload || !hasReading || value > 3.0) {
            // Meme #6 (Photo 6): Diode open / reversed
            s.mood = Broken;
            s.banner = "[ ->|- ]  DIODE OPEN";
            s.headline = "GO HOME BRO\nYOU CAN'T FIX IT";
            s.subtitle = "One-way street - flip probes!";
        } else if (value < 0.05) {
            // Meme #6 (Photo 6): Diode shorted 0.00V
            s.mood = ShortWarn;
            s.banner = "[ ->|- ]  DIODE SHORT";
            s.headline = "GO HOME BRO\nYOU CAN'T FIX IT";
            s.subtitle = "Dead short 0.00V! Swap diode!";
        } else {
            s.mood = FullPower;
            s.banner = "[ ->|- ]  DIODE TEST";
            s.headline = "JUICE FLOWS!";
            s.subtitle = "Healthy diode, nice!";
        }
        return s;
    case F::Capacitance:
        if (overload || (hasReading && value >= 3e-10)) {
            // Meme #8 (Photo 4): Fluke 15B+ Ice-Blue Backlight (#00A8FF) — BAD CAPACITOR!
            s.mood = IceBlueCap;
            s.banner = "[ -||- ]  CAP DETECTED";
            s.headline = "BAD CAPACITOR!";
            s.subtitle = "Golden rule: blame the cap first!";
        } else {
            s.mood = Idle;
            s.banner = "[ -||- ]  CAPACITOR";
            s.headline = "POKE A CAP!";
            s.subtitle = "Discharge first! Touch a cap!";
        }
        return s;
    case F::MillivoltsDc:
    case F::MillivoltsAc:
        s.banner = (function == F::MillivoltsAc) ? "[ mV AC~ ]  MILLIVOLTS" : "[ mV DC ]  MILLIVOLTS";
        if (overload || (hasReading && value >= 0.005)) {
            s.mood = Resist;
            s.headline = "TINY JUICE!";
            s.subtitle = "Smaller than my paycheck";
        } else {
            s.mood = Idle;
            s.headline = "ZERO JUICE";
            s.subtitle = "Literally nothing here";
        }
        return s;
    case F::Temperature:
        s.banner = "[ TEMP ]  THERMAL";
        if (overload || !hasReading) {
            s.mood = Idle;
            s.headline = "POKE IT!";
            s.subtitle = "Touch something hot or cold";
        } else if (signedVal < 10.0) {
            s.mood = Resist;
            s.headline = "CHILLY!";
            s.subtitle = "Brrr... freezing cold";
        } else if (signedVal < 50.0) {
            s.mood = FullPower;
            s.headline = "COZY!";
            s.subtitle = "Room temp vibes";
        } else {
            s.mood = Dead;
            s.headline = "TOO SPICY!";
            s.subtitle = "Watch your fingers!";
        }
        return s;
    default:
        s.mood = SataGreen;
        s.banner = "[ DMM ]  READY";
        s.headline = "CLOCKING OUT!";
        s.subtitle = "Shift is over. Probes refuse OT!";
        return s;
    }
#endif
}

void MemeCard::formatLive(dmm::Function function, const dmm::Result &result, DataStatus status,
                          bool held, char *out, size_t cap) {
    using F = dmm::Function;
    const char *prefix = held ? "HOLD" : "LIVE";
    const char *modeTag = "";
    switch (function) {
    case F::VoltageDc:
    case F::MillivoltsDc:
    case F::CurrentDc:
    case F::MilliampsDc:
    case F::CurrentLoop:
        modeTag = " DC";
        break;
    case F::VoltageAc:
        modeTag = dmm::Functions::vfc(result) ? " AC VFC" : " AC";
        break;
    case F::MillivoltsAc:
    case F::CurrentAc:
    case F::MilliampsAc:
        modeTag = " AC";
        break;
    default:
        break;
    }

    if (status == DataStatus::NoData) {
        std::snprintf(out, cap, "%s: --%s", prefix, modeTag);
        return;
    }
    if (result.primary.status == DataStatus::Overload) {
        std::snprintf(out, cap, "%s: OL%s", prefix, modeTag);
        return;
    }
    char num[32];
    const char *unit = "";
    if (!MeterText::shown(result, num, sizeof num, unit)) {
        std::snprintf(out, cap, "%s: --%s", prefix, modeTag);
        return;
    }
    if (unit && *unit) std::snprintf(out, cap, "%s: %s %s%s", prefix, num, unit, modeTag);
    else std::snprintf(out, cap, "%s: %s%s", prefix, num, modeTag);
}

void MemeCard::create(lv_obj_t *parent) {
    clear();
    panel_ = lv_obj_create(parent);
    lv_obj_remove_style_all(panel_);
    lv_obj_set_scrollable(panel_, false);
    lv_obj_set_style_bg_color(panel_, lv_color_hex(0x05080F), 0);
    lv_obj_set_style_bg_opa(panel_, LV_OPA_COVER, 0);
    lv_obj_set_hidden(panel_, true);

    card_ = lv_obj_create(panel_);
    lv_obj_remove_style_all(card_);
    lv_obj_set_scrollable(card_, false);
    lv_obj_set_pos(card_, 4, 4);
    lv_obj_set_size(card_, 312, 180);
    lv_obj_set_style_radius(card_, 12, 0);
    lv_obj_set_style_border_width(card_, 3, 0);
    lv_obj_set_style_border_opa(card_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(card_, LV_OPA_COVER, 0);
    lv_obj_set_style_clip_corner(card_, true, 0);

    // Zone 1A: DC Voltage battery/power bar widget (inner card width 306)
    battWrap_ = lv_obj_create(card_);
    lv_obj_remove_style_all(battWrap_);
    lv_obj_set_scrollable(battWrap_, false);
    lv_obj_set_pos(battWrap_, 0, 6);
    lv_obj_set_size(battWrap_, 306, 30);

    battShell_ = lv_obj_create(battWrap_);
    lv_obj_remove_style_all(battShell_);
    lv_obj_set_scrollable(battShell_, false);
    lv_obj_set_pos(battShell_, 14, 3);
    lv_obj_set_size(battShell_, 178, 24);
    lv_obj_set_style_radius(battShell_, 5, 0);
    lv_obj_set_style_border_width(battShell_, 2, 0);
    lv_obj_set_style_border_opa(battShell_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(battShell_, lv_color_hex(0x090E17), 0);
    lv_obj_set_style_bg_opa(battShell_, LV_OPA_COVER, 0);

    battBar_ = lv_bar_create(battShell_);
    lv_obj_remove_style_all(battBar_);
    lv_obj_set_pos(battBar_, 3, 3);
    lv_obj_set_size(battBar_, 168, 14);
    lv_bar_set_range(battBar_, 0, 100);
    lv_bar_set_value(battBar_, 0, LV_ANIM_OFF);
    lv_obj_set_style_radius(battBar_, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(battBar_, lv_color_hex(0x162030), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(battBar_, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(battBar_, 3, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(battBar_, LV_OPA_COVER, LV_PART_INDICATOR);

    battNub_ = lv_obj_create(battWrap_);
    lv_obj_remove_style_all(battNub_);
    lv_obj_set_pos(battNub_, 192, 9);
    lv_obj_set_size(battNub_, 6, 12);
    lv_obj_set_style_radius(battNub_, 2, 0);
    lv_obj_set_style_bg_opa(battNub_, LV_OPA_COVER, 0);

    battTag_ = lv_label_create(battWrap_);
    lv_obj_remove_style_all(battTag_);
    lv_obj_set_pos(battTag_, 204, 7);
    lv_obj_set_size(battTag_, 94, 18);
    lv_obj_set_style_text_font(battTag_, &openosc_ui_14, 0);
    lv_obj_set_style_text_align(battTag_, LV_TEXT_ALIGN_LEFT, 0);
    lv_label_set_text(battTag_, "0%");

    // Zone 1B: Mode badge & danger banner
    banner_ = lv_obj_create(card_);
    lv_obj_remove_style_all(banner_);
    lv_obj_set_scrollable(banner_, false);
    lv_obj_set_pos(banner_, 14, 7);
    lv_obj_set_size(banner_, 278, 28);
    lv_obj_set_style_radius(banner_, 8, 0);
    lv_obj_set_style_border_width(banner_, 2, 0);
    lv_obj_set_style_border_opa(banner_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(banner_, LV_OPA_COVER, 0);
    lv_obj_set_hidden(banner_, true);

    bannerLabel_ = lv_label_create(banner_);
    lv_obj_remove_style_all(bannerLabel_);
    lv_label_set_long_mode(bannerLabel_, LV_LABEL_LONG_CLIP);
    lv_obj_set_width(bannerLabel_, 268);
    lv_obj_set_style_text_font(bannerLabel_, SubFont, 0);
    lv_obj_set_style_text_align(bannerLabel_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(bannerLabel_);

    // Zone 2: Center big headline container (exact vertical + horizontal centering)
    headBox_ = lv_obj_create(card_);
    lv_obj_remove_style_all(headBox_);
    lv_obj_set_scrollable(headBox_, false);
    lv_obj_set_pos(headBox_, 5, 37);
    lv_obj_set_size(headBox_, 296, 90);

    headline_ = lv_label_create(headBox_);
    lv_obj_remove_style_all(headline_);
    lv_label_set_long_mode(headline_, LV_LABEL_LONG_CLIP);
    lv_obj_set_width(headline_, 296);
    lv_obj_set_style_text_font(headline_, HeadlineFont, 0);
    lv_obj_set_style_text_align(headline_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_line_space(headline_, HeadlineLineSpace, 0);
    lv_obj_center(headline_);

    // Zone 3: Divider + witty subtitle + live proof / safety readout badge
    divider_ = lv_obj_create(card_);
    lv_obj_remove_style_all(divider_);
    lv_obj_set_pos(divider_, 18, 128);
    lv_obj_set_size(divider_, 270, 1);
    lv_obj_set_style_bg_opa(divider_, 110, 0);

    subtitle_ = lv_label_create(card_);
    lv_obj_remove_style_all(subtitle_);
    lv_label_set_long_mode(subtitle_, LV_LABEL_LONG_CLIP);
    lv_obj_set_pos(subtitle_, 5, 131);
    lv_obj_set_width(subtitle_, 296);
    lv_obj_set_style_text_font(subtitle_, SubFont, 0);
    lv_obj_set_style_text_align(subtitle_, LV_TEXT_ALIGN_CENTER, 0);

    live_ = lv_label_create(card_);
    lv_obj_remove_style_all(live_);
    lv_label_set_long_mode(live_, LV_LABEL_LONG_CLIP);
    lv_obj_set_pos(live_, 8, 156);
    lv_obj_set_size(live_, 288, 14);
    lv_obj_set_style_text_font(live_, &openosc_ui_12, 0);
    lv_obj_set_style_text_align(live_, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_text_color(live_, lv_color_hex(0x94A3B8), 0);

    reset();
}

void MemeCard::clear() {
    panel_ = card_ = battWrap_ = battShell_ = battBar_ = battNub_ = battTag_ = nullptr;
    banner_ = bannerLabel_ = headBox_ = headline_ = divider_ = subtitle_ = live_ = nullptr;
    reset();
}

void MemeCard::reset() {
    active_ = false;
    flashing_ = false;
    flashPhase_ = false;
    showBattery_ = false;
    lastShowLive_ = false;
    lastSafetyLive_ = false;
    lastMood_ = 255;
    lastBattPct_ = -1;
    lastY_ = -1;
    lastHeight_ = -1;
    lastHeadline_ = nullptr;
    lastSubtitle_ = nullptr;
    lastBanner_ = nullptr;
    lastBattTag_[0] = 0;
    lastLive_[0] = 0;
}

void MemeCard::hide() {
    if (panel_ && !lv_obj_is_hidden(panel_)) lv_obj_set_hidden(panel_, true);
    active_ = false;
    flashing_ = false;
}

void MemeCard::applyPalette(uint8_t mood, bool flashPhase) {
    const auto p = paletteFor(mood, flashPhase);
    lv_obj_set_style_border_color(card_, lv_color_hex(p.border), 0);
    lv_obj_set_style_bg_color(card_, lv_color_hex(p.cardBg), 0);
    lv_obj_set_style_border_color(battShell_, lv_color_hex(p.border), 0);
    lv_obj_set_style_bg_color(battBar_, lv_color_hex(p.barFill), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(battNub_, lv_color_hex(p.border), 0);
    lv_obj_set_style_text_color(battTag_, lv_color_hex(p.badgeText), 0);
    lv_obj_set_style_border_color(banner_, lv_color_hex(p.border), 0);
    lv_obj_set_style_bg_color(banner_, lv_color_hex(p.badgeBg), 0);
    lv_obj_set_style_text_color(bannerLabel_, lv_color_hex(p.badgeText), 0);
    lv_obj_set_style_text_color(headline_, lv_color_hex(p.headText), 0);
    lv_obj_set_style_bg_color(divider_, lv_color_hex(p.border), 0);
    lv_obj_set_style_text_color(subtitle_, lv_color_hex(p.subText), 0);
    lv_obj_set_style_text_color(live_, lv_color_hex(lastSafetyLive_ ? 0xFFFFFF : p.liveText), 0);
}

void MemeCard::update(int y, int height, dmm::Function function, const dmm::Result &result,
                      DataStatus status, bool held, uint8_t mode) {
    if (!panel_) return;
    if (y != lastY_ || height != lastHeight_) {
        lastY_ = y;
        lastHeight_ = height;
        lv_obj_set_pos(panel_, 0, y);
        lv_obj_set_size(panel_, 320, height);
        const int cardH = std::min(180, std::max(160, height - 8));
        lv_obj_set_pos(card_, 4, (height - cardH) / 2);
        lv_obj_set_size(card_, 312, cardH);
    }
    if (lv_obj_is_hidden(panel_)) lv_obj_set_hidden(panel_, false);

    const auto state = evaluate(function, result, status);
    const bool firstShow = !active_;
    active_ = true;
    flashing_ = state.flashing;
    if (!flashing_) flashPhase_ = false;

    const bool safetyChanged = firstShow || state.safetyForceLive != lastSafetyLive_;
    lastSafetyLive_ = state.safetyForceLive;

    if (firstShow || state.mood != lastMood_ || safetyChanged) {
        lastMood_ = state.mood;
        applyPalette(state.mood, flashPhase_);
    }

    if (firstShow || state.battery != showBattery_) {
        showBattery_ = state.battery;
        lv_obj_set_hidden(battWrap_, !state.battery);
        lv_obj_set_hidden(banner_, state.battery);
    }

    if (state.battery) {
        if (firstShow || state.battPct != lastBattPct_) {
            lastBattPct_ = state.battPct;
            lv_bar_set_value(battBar_, state.battPct, LV_ANIM_OFF);
        }
        if (firstShow || std::strcmp(state.battTag, lastBattTag_)) {
            std::snprintf(lastBattTag_, sizeof lastBattTag_, "%s", state.battTag);
            lv_label_set_text(battTag_, lastBattTag_);
        }
    } else if (firstShow || state.banner != lastBanner_) {
        lastBanner_ = state.banner;
        lv_label_set_text(bannerLabel_, state.banner);
        lv_obj_center(bannerLabel_);
    }

    if (firstShow || state.headline != lastHeadline_) {
        lastHeadline_ = state.headline;
        lv_label_set_text(headline_, state.headline);
        lv_obj_center(headline_);
    }

    if (firstShow || state.subtitle != lastSubtitle_) {
        lastSubtitle_ = state.subtitle;
        lv_label_set_text(subtitle_, state.subtitle);
    }

    // Strict Electrical Safety Rule: hazardous voltage (>=36V / OL) or heavy current (>=5A / >=400mA / OL)
    // ALWAYS forces the bottom live readout visible and high-contrast, even in Mode 1 (Pure Comedy).
    const bool showLive = (mode == ModeRich) || state.safetyForceLive;
    if (firstShow || showLive != lastShowLive_) {
        lastShowLive_ = showLive;
        lv_obj_set_hidden(live_, !showLive);
        lv_obj_set_y(subtitle_, showLive ? 131 : PureSubtitleY);
    }
    if (showLive) {
        char liveBuf[48];
        formatLive(function, result, status, held, liveBuf, sizeof liveBuf);
        if (firstShow || std::strcmp(liveBuf, lastLive_)) {
            std::snprintf(lastLive_, sizeof lastLive_, "%s", liveBuf);
            lv_label_set_text(live_, lastLive_);
        }
    }
}

void MemeCard::tick(uint32_t now) {
    if (!active_ || !flashing_ || !panel_ || lv_obj_is_hidden(panel_)) return;
    const bool phase = ((now / 420U) & 1U) != 0;
    if (phase == flashPhase_) return;
    flashPhase_ = phase;
    applyPalette(lastMood_, flashPhase_);
}
} // namespace openosc::ui
