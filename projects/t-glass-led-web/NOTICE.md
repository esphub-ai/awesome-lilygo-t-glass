# Notice

The board details in `led_web/led_board.h` and `led_web/led_board.c` come from LILYGO's T-Glass library. No other upstream source file is copied.

- Pins (`BOARD_DISP_*`, `BOARD_TOUCH_BUTTON`, `BOARD_VIBRATION_PIN`), the touch threshold, the window position and the JD9613 initialisation sequence (`jd9613_cmd`), reset timing and default brightness from [Xinyuan-LilyGO/LilyGO-T-Wristband-and-T-Glass](https://github.com/Xinyuan-LilyGO/LilyGO-T-Wristband-and-T-Glass/tree/99ae22477daeaec55714f6b31e0219407dd52439) at commit `99ae22477daeaec55714f6b31e0219407dd52439`: `src/LilyGo_Wristband.h`, `src/LilyGo_Wristband.cpp`, `src/initSequence.cpp`, `src/initSequence.h` and `examples/Glass*/GlassHelloWorld`. [Xinyuan-LilyGO/T-GlassV2](https://github.com/Xinyuan-LilyGO/T-GlassV2/tree/35a3dca16b0908a7ae91c9ceaedc9a0200feea63) at `35a3dca16b0908a7ae91c9ceaedc9a0200feea63` has the same files.

Those files are licensed under the MIT License:

```
MIT License

Copyright (c) 2024 LilyGo
Copyright (c) 2023 ShenZhen XinYuan Electronic Technology Co., Ltd

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

The rest of this project, including the effects, button logic, web page and API, comes from `esphub-ai/awesome-lilygo-t-dongle` `projects/t-dongle-led-web` (MIT).
