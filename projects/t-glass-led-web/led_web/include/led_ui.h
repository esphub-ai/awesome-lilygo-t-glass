// SPDX-License-Identifier: MIT
// The 126x126 window seen through the T-Glass prism: a virtual lamp and its
// status. Hardware independent: the host simulation renders it.
#pragma once

#include "led_logic.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LED_UI_WIDTH 126
#define LED_UI_HEIGHT 126

typedef struct {
    led_settings_t settings;
    led_rgb_t live; // The effect color now, before the brightness is applied
    char ip[16];    // Empty while Wi-Fi is not connected
} led_ui_status_t;

typedef void (*led_ui_reader_t)(led_ui_status_t *status);

// Builds the window on the default LVGL display and refreshes it every 40 ms from read.
void led_ui_create(led_ui_reader_t read);

// The prism layout the window is currently drawn for. The display driver's flush
// callback reads it; it changes only inside lv_timer_handler(), followed by a full redraw.
led_prism_t led_ui_prism(void);

#ifdef __cplusplus
}
#endif
