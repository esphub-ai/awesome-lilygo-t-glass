# awesome-lilygo-t-glass

EspHub projects and firmware examples for LILYGO T-Glass.

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [LILYGO T-Glass](https://esphub.ai/boards/lilygo/t-glass)
- **Project pages:** [T-Glass LED Web](https://esphub.ai/projects/t-glass-led-web)
- **Compare:** [ESP32-S3 boards with display](https://esphub.ai/boards/best/esp32-s3-display)
- **Browse:** [All LILYGO boards](https://esphub.ai/boards/lilygo) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | PSRAM |
|---|---|---|---|---|
| `lilygo/t-glass` | LILYGO T-Glass | `esp32s3` | 4 MB (Quad) | 2 MB (Quad) |

## Projects (1)

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| [t-glass-led-web](projects/t-glass-led-web) | T-Glass LED Web | `lilygo/t-glass` | `e9e7c911-b684-4309-a017-e9413e61ea74` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
