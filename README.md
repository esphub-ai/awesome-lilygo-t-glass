# awesome-lilygo-t-glass

EspHub projects and firmware examples for LILYGO T-Glass.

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
