// SPDX-License-Identifier: MIT
#include "led_ui.h"

#include <stdio.h>
#include <string.h>

#include "lvgl.h"

#define REFRESH_MS 40
#define LAMP_SIZE 56
#define LAMP_Y 8
#define GLOW_WIDTH 18

static led_ui_reader_t s_read;
static lv_obj_t *s_lamp;
static lv_obj_t *s_name;
static lv_obj_t *s_detail;
static lv_obj_t *s_web;
static led_ui_status_t s_shown;
static led_rgb_t s_shown_lamp;
static led_prism_t s_prism = LED_PRISM_V2;
static bool s_first = true;

led_prism_t led_ui_prism(void)
{
    return s_prism;
}

static lv_obj_t *label(lv_obj_t *parent, const lv_font_t *font, uint32_t color, lv_coord_t y)
{
    lv_obj_t *obj = lv_label_create(parent);
    lv_obj_set_style_text_font(obj, font, 0);
    lv_obj_set_style_text_color(obj, lv_color_hex(color), 0);
    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_width(obj, LED_UI_WIDTH - 4);
    lv_obj_set_pos(obj, 2, y);
    return obj;
}

static lv_color_t to_lv(led_rgb_t c)
{
    return lv_color_make(c.r, c.g, c.b);
}

static void refresh(lv_timer_t *timer)
{
    (void)timer;
    led_ui_status_t now = {0};
    s_read(&now);
    const led_settings_t *set = &now.settings;

    if (s_first || set->prism != s_prism) {
        // The flush callback maps the window for this prism; redraw all of it.
        s_prism = set->prism;
        lv_obj_invalidate(lv_scr_act());
    }
    if (s_first || set->effect != s_shown.settings.effect) {
        lv_label_set_text(s_name, led_effect_label(set->effect));
    }
    if (s_first || set->brightness != s_shown.settings.brightness ||
        memcmp(&set->color, &s_shown.settings.color, sizeof(set->color)) != 0) {
        char hex[8];
        led_color_to_hex(set->color, hex);
        for (char *c = hex; *c; ++c) {
            if (*c >= 'a' && *c <= 'f') *c = (char)(*c - 'a' + 'A');
        }
        lv_label_set_text_fmt(s_detail, "%s  %u%%", hex, (unsigned)set->brightness);
    }
    if (s_first || strcmp(now.ip, s_shown.ip) != 0) {
        if (now.ip[0]) {
            lv_label_set_text_fmt(s_web, "http://%s/", now.ip);
            lv_obj_set_style_text_color(s_web, lv_color_hex(0x4cd964), 0);
        } else {
            lv_label_set_text(s_web, LV_SYMBOL_WIFI " Connecting...");
            lv_obj_set_style_text_color(s_web, lv_color_hex(0x8a8a8a), 0);
        }
    }
    led_rgb_t lamp = led_lamp_color(set, now.live);
    if (s_first || memcmp(&lamp, &s_shown_lamp, sizeof(lamp)) != 0) {
        lv_obj_set_style_bg_color(s_lamp, to_lv(lamp), 0);
        lv_obj_set_style_shadow_color(s_lamp, to_lv(lamp), 0);
        s_shown_lamp = lamp;
    }
    s_shown = now;
    s_first = false;
}

void led_ui_create(led_ui_reader_t read)
{
    s_read = read;
    lv_obj_t *scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    // The virtual lamp: a disc with a glow of its own color. The thin ring keeps
    // its outline visible while the lamp is off.
    s_lamp = lv_obj_create(scr);
    lv_obj_remove_style_all(s_lamp);
    lv_obj_clear_flag(s_lamp, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(s_lamp, LAMP_SIZE, LAMP_SIZE);
    lv_obj_set_pos(s_lamp, (LED_UI_WIDTH - LAMP_SIZE) / 2, LAMP_Y);
    lv_obj_set_style_radius(s_lamp, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(s_lamp, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_lamp, 1, 0);
    lv_obj_set_style_border_color(s_lamp, lv_color_hex(0x303030), 0);
    lv_obj_set_style_shadow_width(s_lamp, GLOW_WIDTH, 0);
    lv_obj_set_style_shadow_spread(s_lamp, 2, 0);
    lv_obj_set_style_shadow_opa(s_lamp, LV_OPA_70, 0);

    s_name = label(scr, &lv_font_montserrat_16, 0xffffff, 74);
    s_detail = label(scr, &lv_font_montserrat_12, 0xb0b0b0, 93);
    s_web = label(scr, &lv_font_montserrat_12, 0x8a8a8a, 109);
    lv_label_set_long_mode(s_web, LV_LABEL_LONG_SCROLL_CIRCULAR);

    refresh(NULL);
    lv_timer_create(refresh, REFRESH_MS, NULL);
}
