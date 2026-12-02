#include "interface.h"
#include "liblvgl/lvgl.h"
#include "pros/rtos.hpp"
#include "autons.h"

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace interface {
namespace {

constexpr int SCREEN_H = 240;
constexpr int COLUMNS = 20;
constexpr int TRAIL = 8;

struct Option { const char* name; Auton value; };
const Option OPTIONS[] = {
    {"RED LEFT", Auton::RED_LEFT},   {"RED RIGHT", Auton::RED_RIGHT},
    {"BLUE LEFT", Auton::BLUE_LEFT}, {"BLUE RIGHT", Auton::BLUE_RIGHT},
    {"SKILLS", Auton::SKILLS},       {"NONE", Auton::NONE},
};
constexpr int OPTION_COUNT = 6;

Auton current = Auton::NONE;
lv_obj_t* buttons[OPTION_COUNT];
lv_obj_t* statusLabel;
lv_obj_t* debugLabels[3];

struct Drop { lv_obj_t* label; int y; int speed; };
Drop drops[COLUMNS];

pros::Mutex textMutex;
char debugText[3][64] = {
    "> wake up, driver...",
    "> follow the white rabbit",
    "> there is no spoon",
};
bool textChanged = true;

lv_color_t green() { return lv_color_hex(0x00FF41); }
lv_color_t darkGreen() { return lv_color_hex(0x003B0F); }
lv_color_t black() { return lv_color_hex(0x000000); }

lv_obj_t* makePanel(lv_obj_t* parent, int x, int y, int w, int h) {
    lv_obj_t* p = lv_obj_create(parent);
    lv_obj_set_pos(p, x, y);
    lv_obj_set_size(p, w, h);
    lv_obj_set_style_bg_color(p, black(), 0);
    lv_obj_set_style_bg_opa(p, LV_OPA_90, 0);
    lv_obj_set_style_border_color(p, green(), 0);
    lv_obj_set_style_border_width(p, 1, 0);
    lv_obj_set_style_radius(p, 0, 0);
    lv_obj_set_style_pad_all(p, 0, 0);
    lv_obj_remove_flag(p, LV_OBJ_FLAG_SCROLLABLE);
    return p;
}

lv_obj_t* makeLabel(lv_obj_t* parent, const char* text) {
    lv_obj_t* l = lv_label_create(parent);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_color(l, green(), 0);
    return l;
}

void refreshSelection() {
    for (int i = 0; i < OPTION_COUNT; i++) {
        bool on = OPTIONS[i].value == current;
        lv_obj_set_style_bg_color(buttons[i], on ? green() : black(), 0);
        lv_obj_set_style_text_color(lv_obj_get_child(buttons[i], 0), on ? black() : green(), 0);
        if (on) lv_label_set_text_fmt(statusLabel, "AUTON: %s", OPTIONS[i].name);
    }
}

void onClick(lv_event_t* e) {
    const Option* option = static_cast<const Option*>(lv_event_get_user_data(e));
    current = option->value;
    refreshSelection();
}

void randomizeTrail(lv_obj_t* label) {
    static const char chars[] = "01234567890101ABCDEFXZ$#*+=<>";
    char text[TRAIL * 2];
    for (int i = 0; i < TRAIL; i++) {
        text[i * 2] = chars[std::rand() % (sizeof(chars) - 1)];
        text[i * 2 + 1] = (i == TRAIL - 1) ? '\0' : '\n';
    }
    lv_label_set_text(label, text);
}

void tick(lv_timer_t*) {
    bool animate = pros::competition::is_disabled();
    for (Drop& d : drops) {
        if (!animate) {
            lv_obj_add_flag(d.label, LV_OBJ_FLAG_HIDDEN);
            continue;
        }
        lv_obj_remove_flag(d.label, LV_OBJ_FLAG_HIDDEN);

        d.y += d.speed;
        if (d.y > SCREEN_H) {
            d.y = -150 - std::rand() % 120;
            d.speed = 3 + std::rand() % 6;
            randomizeTrail(d.label);
        }
        lv_obj_set_y(d.label, d.y);
    }

    if (textMutex.take(0)) {
        if (textChanged) {
            for (int i = 0; i < 3; i++) lv_label_set_text(debugLabels[i], debugText[i]);
            textChanged = false;
        }
        textMutex.give();
    }
}

} // namespace

void init() {
    lv_obj_t* screen = lv_obj_create(nullptr);
    lv_obj_set_style_bg_color(screen, black(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    // falling code (created first so it sits behind everything)
    for (int i = 0; i < COLUMNS; i++) {
        drops[i].label = makeLabel(screen, "");
        lv_obj_set_style_text_color(drops[i].label, lv_color_hex(0x00C833), 0);
        lv_obj_set_style_text_opa(drops[i].label, LV_OPA_80, 0);
        randomizeTrail(drops[i].label);
        drops[i].y = std::rand() % 340 - 140;
        drops[i].speed = 3 + std::rand() % 6;
        lv_obj_set_pos(drops[i].label, 6 + i * 24, drops[i].y);
    }

    // header
    lv_obj_t* header = makePanel(screen, 8, 6, 464, 30);
    lv_obj_align(makeLabel(header, "1233e // 2026-2027 // cphs"), LV_ALIGN_LEFT_MID, 8, 0);
    statusLabel = makeLabel(header, "");
    lv_obj_align(statusLabel, LV_ALIGN_RIGHT_MID, -8, 0);

    // autonomous selector, 3 x 2 grid
    for (int i = 0; i < OPTION_COUNT; i++) {
        lv_obj_t* b = makePanel(screen, 8 + (i % 3) * 157, 42 + (i / 3) * 50, 150, 44);
        lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(b, darkGreen(), LV_STATE_PRESSED);
        lv_obj_center(makeLabel(b, OPTIONS[i].name));
        lv_obj_add_event_cb(b, onClick, LV_EVENT_CLICKED, const_cast<Option*>(&OPTIONS[i]));
        buttons[i] = b;
    }

    // debug terminal
    lv_obj_t* terminal = makePanel(screen, 8, 146, 464, 88);
    lv_obj_set_style_bg_opa(terminal, LV_OPA_70, 0);
    for (int i = 0; i < 3; i++) {
        debugLabels[i] = makeLabel(terminal, "");
        lv_obj_set_pos(debugLabels[i], 8, 10 + i * 25);
        lv_obj_set_width(debugLabels[i], 446);
        lv_label_set_long_mode(debugLabels[i], LV_LABEL_LONG_CLIP);
    }

    refreshSelection();
    textChanged = true;
    lv_timer_create(tick, 60, nullptr);
    lv_screen_load(screen);
}

Auton selected() { return current; }

void print(int line, const char* format, ...) {
    if (line < 0 || line > 2) return;
    textMutex.take();
    va_list args;
    va_start(args, format);
    std::vsnprintf(debugText[line], sizeof(debugText[line]), format, args);
    va_end(args);
    textChanged = true;
    textMutex.give();
}

} // namespace brain_ui
