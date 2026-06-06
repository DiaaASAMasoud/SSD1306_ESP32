# Display Module
Made by Diaa Ahmed Masoud

Handles all display-related functionality for the SSD1306 128x64 OLED.

## Structure

| File | Responsibility |
|---|---|
| `lcd_driver.c/h` | Hardware init and framebuffer flush over I2C |
| `lcd_writer.c/h` | Drawing primitives (pixel, char, string, symbol, line) |
| `lcd_writer_font.h` | 5x8 bitmap font and custom symbol bitmaps |
| `lcd_log.c/h` | Scrolling log queue with counter prefix |

## Architecture

```
Application
    ↓
lcd_log      — formats and queues log messages
lcd_writer   — draws into framebuffer (font, symbols, shapes)
lcd_driver   — pushes framebuffer to hardware over I2C
    ↓
SSD1306 OLED (128×64, monochrome)
```

## Hardware

| Signal | GPIO |
|---|---|
| SDA | 21 |
| SCL | 22 |
| VCC | 3.3V |
| GND | GND |

## Display Layout

```
┌────────────────────────────────┐
│ [weather] [temp]°C  [wifi/ant] │  ← Panel (y=0, 8px)
├────────────────────────────────┤  ← Separator line (y=9)
│ [000] log message 0            │  ← y=12
│ [001] log message 1            │  ← y=22
│ [002] log message 2            │  ← y=32
│ [003] log message 3            │  ← y=42
└────────────────────────────────┘
```

## Notes

- Framebuffer is 1-bit per pixel, 1024 bytes total
- Font is 5×8px with 1px spacing — 21 chars per line max
- Custom symbols stored in `lcd_writer_font.h` — indexed via `SYM_*` defines
- I2C runs at 400kHz (Fast Mode) with internal pull-ups enabled
- `lcd_driver` keeps panel handle private — only accessible via `lcd_driver_flush()`
- Drawing functions return `esp_err_t` — check return values in calling code
