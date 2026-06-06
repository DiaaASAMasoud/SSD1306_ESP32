#include "lcd_driver.h"


static const char *TAG = "LCD_DRV";

/* Panel handle kept private — only accessible via lcd_driver_flush */
static esp_lcd_panel_handle_t s_panel = NULL;

esp_err_t lcd_driver_init(void)
{
    if (s_panel != NULL)
    {
        ESP_LOGW(TAG, "Already initialized");
        return ESP_OK;
    }

    /* I2C master bus — physical layer */
    i2c_master_bus_config_t bus_cfg = {
        .clk_source                   = I2C_CLK_SRC_DEFAULT,
        .i2c_port                     = LCD_I2C_PORT,
        .scl_io_num                   = LCD_SCL_GPIO,
        .sda_io_num                   = LCD_SDA_GPIO,
        .glitch_ignore_cnt            = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    esp_err_t ret = i2c_new_master_bus(&bus_cfg, &bus);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "I2C bus init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    /* Panel IO — I2C transport layer */
    esp_lcd_panel_io_handle_t io;
    esp_lcd_panel_io_i2c_config_t io_cfg = {
        .dev_addr            = LCD_I2C_ADDR,
        .scl_speed_hz        = LCD_I2C_SPEED_HZ,
        .control_phase_bytes = 1,
        .dc_bit_offset       = 6,
        .lcd_cmd_bits        = 8,
        .lcd_param_bits      = 8,
    };
    ret = esp_lcd_new_panel_io_i2c(bus, &io_cfg, &io);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Panel IO init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    /* SSD1306 panel driver */
    esp_lcd_panel_dev_config_t panel_cfg = {
        .bits_per_pixel = 1,
        .reset_gpio_num = -1,
    };
    esp_lcd_panel_ssd1306_config_t ssd1306_cfg = {
        .height = LCD_V_RES,
    };
    panel_cfg.vendor_config = &ssd1306_cfg;

    ret = esp_lcd_new_panel_ssd1306(io, &panel_cfg, &s_panel);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "SSD1306 init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    ret = esp_lcd_panel_reset(s_panel);
    if (ret != ESP_OK) return ret;

    ret = esp_lcd_panel_init(s_panel);
    if (ret != ESP_OK) return ret;

    ret = esp_lcd_panel_disp_on_off(s_panel, true);
    if (ret != ESP_OK) return ret;

    ESP_LOGI(TAG, "SSD1306 ready (%dx%d)", LCD_H_RES, LCD_V_RES);
    return ESP_OK;
}

esp_err_t lcd_driver_flush(const uint8_t *fb)
{
    if (fb == NULL)      return ESP_ERR_INVALID_ARG;
    if (s_panel == NULL) return ESP_ERR_INVALID_STATE;

    return esp_lcd_panel_draw_bitmap(s_panel, 0, 0, LCD_H_RES, LCD_V_RES, fb);
}