// SPDX-License-Identifier: MIT
// LILYGO T-Glass hardware. Pins from Xinyuan-LilyGO/LilyGO-T-Wristband-and-T-Glass
// src/LilyGo_Wristband.h, which match the product page pin map and the schematic.
#pragma once

#include <stdbool.h>

#include "sdkconfig.h"

#if !CONFIG_IDF_TARGET_ESP32S3
#error "Unsupported target: build for lilygo/t-glass (ESP32-S3)"
#endif

#define BOARD_NAME "T-Glass"

// 1.1" JD9613 AMOLED on SPI, 126x294 pixels in portrait.
#define PIN_LCD_CS 17
#define PIN_LCD_SCK 15
#define PIN_LCD_MOSI 16
#define PIN_LCD_DC 21
#define PIN_LCD_RST 18
#define LCD_PCLK_HZ (40 * 1000 * 1000)
#define LCD_PANEL_WIDTH 126
#define LCD_PANEL_HEIGHT 294
// The prism shows the bottom 126x126 of the panel (rows 168..293).
#define LCD_WINDOW_ROW 168
// AMOLED_DEFAULT_BRIGHTNESS in LILYGO's src/initSequence.h (0..255, command 0x51).
#define LCD_BRIGHTNESS 175

// Side touch button: touch channel 14 on GPIO14, active threshold 2000 as in
// LILYGO's touchAttachInterrupt(BOARD_TOUCH_BUTTON, touchISR, 2000).
#define PIN_TOUCH_BUTTON 14
#define TOUCH_CHANNEL 14
#define TOUCH_ACTIVE_THRESHOLD 2000

// Vibration motor enable, held low so the motor stays off.
#define PIN_VIBRATION 38

// Touch button GPIO, panel reset and initialisation, a black panel, then the LVGL
// display driver for the 126x126 window.
void led_board_init(void);
// Runs LVGL from its own task. Call after the window is built.
void led_board_start_lvgl(void);
bool led_board_button_pressed(void);
