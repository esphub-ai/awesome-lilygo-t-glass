# T-Glass LED Web

Turn the 1.1" AMOLED of the LILYGO T-Glass into a virtual lamp and control it from the side touch button, a web page or EspHub.

The T-Glass has no LED the ESP32-S3 can drive (its only LED is the red charge indicator on the TP4054 charger's CHRG pin), so the lamp is drawn on the display. The prism shows only the bottom 126x126 of the 294x126 JD9613 panel; that window holds a glowing disc in the lamp's live color, the effect name, the color and brightness, and the web address. The rest of the panel stays black. Brightness scales the lamp's pixels; the text keeps a fixed brightness so it stays readable.

## Touch button

| Action | Result |
|---|---|
| Tap | Next effect: Rainbow, Breathe, Solid, Blink, Candle, Off |
| Hold for 0.7 s | Next palette color. Rainbow, Candle and Off switch to Solid so the color shows. |

Settings are saved 2 s after the last change and restored at boot.

## Web page

- LAN: `http://<device-ip>/`, shown in the glasses once Wi-Fi is up.
- Anywhere: `https://<device-slug>.esphub.sh` through the EspHub tunnel, signed in with the EspHub account that owns the glasses. The tunnel keeps its TLS buffers in the 2 MB PSRAM.

The page polls the glasses every 2 s, so touch button changes show up in the browser.

### API

| Method | Path | Body | Response |
|---|---|---|---|
| `GET` | `/api/state` | | Status JSON |
| `POST` | `/api/state` | `{"effect":"solid","color":"#00ff88","brightness":50}`, `{"next":"effect"}` / `{"next":"color"}` or `{"prism":"v1"}`. Absent fields are kept. | Status JSON, or `400` with `{"ok":false,"error":...}` |

Status JSON: `{"board":"T-Glass","effect":"solid","effects":[...],"palette":[...],"color":"#00ff88","brightness":50,"prism":"v2","ip":"192.168.1.42","hub":true}`.

## EspHub

- `devices_send` payloads: `"status"`, `"next"`, or the same object as `POST /api/state`. A message with an ID gets the status JSON as its reply.
- Console command: `led [status|next|effect <name>|color <#rrggbb|next>|brightness <0..100>|prism <v2|v1>]`.
- Every change is logged with `ESP_LOGI` and sent as an `led_state` event with its source (`button`, `web`, `esphub` or `command`).

## Prism

LILYGO shipped two prisms on the same hardware. The default, `v2`, draws the window upright, as LILYGO's `examples/GlassV2` do. If the glasses show the lamp mirrored or on its side, the unit has the first prism (`examples/Glass`, landscape plus a horizontal flip): pick **First prism** in the web page, run `led prism v1`, or send `{"prism":"v1"}`.

## Hardware

Pins and the panel set-up come from LILYGO's [LilyGO-T-Wristband-and-T-Glass](https://github.com/Xinyuan-LilyGO/LilyGO-T-Wristband-and-T-Glass/tree/99ae22477daeaec55714f6b31e0219407dd52439) library (`src/LilyGo_Wristband.h`, `src/initSequence.cpp`) and match the product page pin map and the schematic. See `NOTICE.md`.

| Part | Pins |
|---|---|
| JD9613 AMOLED (SPI) | CS 17, SCK 15, MOSI 16, DC 21, RST 18 |
| Side touch button | GPIO14, touch channel 14, threshold 2000 |
| Vibration motor | GPIO38, held low |

Not tested on real hardware yet.
