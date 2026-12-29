#pragma once
#include "lvgl.h"
#include "openosc/data/status.hpp"
#include "openosc/measurement/dmm/function.hpp"
#include "openosc/measurement/dmm/result.hpp"
#include <cstdint>

namespace openosc::ui {
// V4 Comment-Section 8-Meme Edition "Sassy / Mood Multimeter" card overlay for the DMM body (320x188).
// Mode 0: Rich Meme + live value proof badge (with AC/DC indicator);
// Mode 1: Pure Comedy (hides live badge ONLY on safe readings; hazardous voltage/current forces live readout visible);
// Mode 2: Off (Original Pro DMM).
class MemeCard {
public:
    static constexpr uint8_t ModeRich = 0;
    static constexpr uint8_t ModePure = 1;
    static constexpr uint8_t ModeOff = 2;
    static constexpr uint8_t ModeCount = 3;

    struct State {
        uint8_t mood = 0;
        bool flashing = false;
        bool battery = false;
        bool safetyForceLive = false;
        int battPct = 0;
        char battTag[12] = "";
        const char *banner = "";
        const char *headline = "";
        const char *subtitle = "";
    };

    static State evaluate(dmm::Function function, const dmm::Result &result, DataStatus status);
    static void formatLive(dmm::Function function, const dmm::Result &result, DataStatus status,
                           bool held, char *out, size_t cap);

    void create(lv_obj_t *parent);
    void clear();
    void hide();
    void reset();
    bool active() const { return active_; }
    lv_obj_t *panel() const { return panel_; }

    void update(int y, int height, dmm::Function function, const dmm::Result &result,
                DataStatus status, bool held, uint8_t mode);
    void tick(uint32_t now);

private:
    void applyPalette(uint8_t mood, bool flashPhase);

    lv_obj_t *panel_ = nullptr;
    lv_obj_t *card_ = nullptr;
    lv_obj_t *battWrap_ = nullptr;
    lv_obj_t *battShell_ = nullptr;
    lv_obj_t *battBar_ = nullptr;
    lv_obj_t *battNub_ = nullptr;
    lv_obj_t *battTag_ = nullptr;
    lv_obj_t *banner_ = nullptr;
    lv_obj_t *bannerLabel_ = nullptr;
    lv_obj_t *headBox_ = nullptr;
    lv_obj_t *headline_ = nullptr;
    lv_obj_t *divider_ = nullptr;
    lv_obj_t *subtitle_ = nullptr;
    lv_obj_t *live_ = nullptr;

    bool active_ = false;
    bool flashing_ = false;
    bool flashPhase_ = false;
    bool showBattery_ = false;
    bool lastShowLive_ = false;
    bool lastSafetyLive_ = false;
    uint8_t lastMood_ = 255;
    int lastBattPct_ = -1;
    int lastY_ = -1;
    int lastHeight_ = -1;
    const char *lastHeadline_ = nullptr;
    const char *lastSubtitle_ = nullptr;
    const char *lastBanner_ = nullptr;
    char lastBattTag_[12] = "";
    char lastLive_[48] = "";
};
} // namespace openosc::ui
