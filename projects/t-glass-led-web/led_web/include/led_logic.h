// SPDX-License-Identifier: MIT
// Hardware-independent part of the T-Glass LED Web app: the virtual lamp's
// effects, the touch button state machine and the JSON state API. The host
// simulation compiles this file unchanged.
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LED_EFFECT_RAINBOW,
    LED_EFFECT_BREATHE,
    LED_EFFECT_SOLID,
    LED_EFFECT_BLINK,
    LED_EFFECT_CANDLE,
    LED_EFFECT_OFF,
    LED_EFFECT_COUNT,
} led_effect_t;

// How the 126x126 window reaches the eye. LILYGO's V2 prism shows the panel
// upright (examples/GlassV2); the first prism needs the image transposed
// (examples/Glass: landscape plus a horizontal flip).
typedef enum {
    LED_PRISM_V2,
    LED_PRISM_V1,
    LED_PRISM_COUNT,
} led_prism_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} led_rgb_t;

// What the user chooses. Brightness is a percentage of the lamp's full color.
typedef struct {
    led_effect_t effect;
    led_rgb_t color; // Used by the breathe, solid and blink effects
    uint8_t brightness;
    led_prism_t prism;
} led_settings_t;

#define LED_DEFAULT_BRIGHTNESS 60
#define LED_SETTINGS_DEFAULT()                                                                     \
    ((led_settings_t){.effect = LED_EFFECT_RAINBOW, .color = {0xff, 0x40, 0x00},                   \
                      .brightness = LED_DEFAULT_BRIGHTNESS, .prism = LED_PRISM_V2})

// "rainbow", "breathe", ...: the names used by the web API and the led command.
const char *led_effect_id(led_effect_t effect);
// "Rainbow", "Breathe", ...: the names shown on the glasses and in the web page.
const char *led_effect_label(led_effect_t effect);
bool led_effect_parse(const char *id, led_effect_t *out);
bool led_effect_uses_color(led_effect_t effect);

// "v2", "v1"
const char *led_prism_id(led_prism_t prism);
bool led_prism_parse(const char *id, led_prism_t *out);

// Long-pressing the touch button steps through these colors.
#define LED_PALETTE_SIZE 8
#define LED_STATUS_JSON_MAX 768
extern const led_rgb_t led_palette[LED_PALETTE_SIZE];
// The palette color after the first palette entry equal to current, or the first entry.
led_rgb_t led_palette_next(led_rgb_t current);

void led_color_to_hex(led_rgb_t color, char out[8]);
// Accepts "#rrggbb" or "rrggbb".
bool led_color_parse(const char *text, led_rgb_t *out);

// The 8-bit color the effect shows at now_ms, before the brightness is applied.
led_rgb_t led_effect_color(const led_settings_t *settings, uint64_t now_ms);

// The color the virtual lamp is drawn with: the effect color scaled by the
// brightness percentage. Black for the Off effect and for 0 %.
led_rgb_t led_lamp_color(const led_settings_t *settings, led_rgb_t effect_color);

// Touch button: debounced, a short touch is a click, holding it is a long press.
typedef enum {
    LED_BTN_NONE,
    LED_BTN_CLICK,
    LED_BTN_LONG_PRESS,
} led_btn_event_t;

#define LED_BTN_DEBOUNCE_MS 30
#define LED_BTN_LONG_PRESS_MS 700

typedef struct {
    bool raw;            // Last sampled level, true while touched
    bool pressed;        // Debounced level
    bool long_reported;  // The current press already fired LED_BTN_LONG_PRESS
    uint64_t raw_since;  // When raw last changed
    uint64_t press_at;   // When the debounced press started
} led_button_t;

void led_button_init(led_button_t *button, bool pressed, uint64_t now_ms);
led_btn_event_t led_button_update(led_button_t *button, bool pressed, uint64_t now_ms);

// What a click and a long press do.
void led_settings_next_effect(led_settings_t *settings);
void led_settings_next_color(led_settings_t *settings);

// Applies a JSON object such as {"effect":"solid","color":"#00ff88","brightness":50}
// or {"next":"effect"} or {"prism":"v1"}. Fields that are absent keep their value.
// On error the settings are unchanged and err holds a message.
bool led_settings_apply_json(led_settings_t *settings, const char *json, char *err, size_t err_len);

typedef struct {
    const char *board;   // "T-Glass"
    const char *ip;      // "" while offline
    bool hub_connected;
} led_status_info_t;

// {"board":...,"effect":...,"effects":[...],"palette":[...],"color":"#rrggbb","brightness":60,
//  "prism":"v2","ip":...,"hub":true}
// Returns the length like snprintf.
int led_status_json(const led_settings_t *settings, const led_status_info_t *info, char *buf, size_t len);

#ifdef __cplusplus
}
#endif
