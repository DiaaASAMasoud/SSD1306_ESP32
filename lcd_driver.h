#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

#include <stdint.h>
#include "esp_err.h"
#include "esp_log.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_io.h"
#include "driver/i2c_master.h"

// ─── Hardware config ─────────────────────────────────────────────────────────
#define LCD_I2C_PORT        0
#define LCD_SCL_GPIO        22
#define LCD_SDA_GPIO        21
#define LCD_I2C_ADDR        0x3C
#define LCD_I2C_SPEED_HZ    400000

// ─── Display resolution ──────────────────────────────────────────────────────
#define LCD_H_RES           128
#define LCD_V_RES           64
#define LCD_FB_SIZE         (LCD_H_RES * LCD_V_RES / 8U)

esp_err_t lcd_driver_init(void);
esp_err_t lcd_driver_flush(const uint8_t *fb);

#endif /* LCD_DRIVER_H */