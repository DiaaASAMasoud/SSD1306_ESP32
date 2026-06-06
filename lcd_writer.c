#include "lcd_writer.h"

esp_err_t draw_pixel(uint8_t *fb, int x, int y)
{   
    if (fb == NULL)             return ESP_ERR_INVALID_ARG;
    if (x < 0 || x >= H_RES)   return ESP_ERR_INVALID_ARG;
    if (y < 0 || y >= V_RES)   return ESP_ERR_INVALID_ARG;

    fb[(y / 8) * H_RES + x] |= (1U << (y % 8));
    return ESP_OK;
}

esp_err_t draw_char(uint8_t *fb, int x, int y, char c)
{

    if (fb == NULL)                     return ESP_ERR_INVALID_ARG;
    if (c < 0x20 || c > 0x7E)          return ESP_ERR_INVALID_ARG;

    esp_err_t ret;

    for(uint8_t i = 0; i < 5 ; i++)
        {
        for(uint8_t j = 0; j < 8 ; j++)
            {
             if(FONT5x8[c-0x20][i]&(1U<<j))
                ret = draw_pixel(fb, x + i, y + j);
                if (ret != ESP_OK) return ret;
            }

        }

    return ESP_OK;

}

esp_err_t draw_string(uint8_t *fb, int x, int y, const char *s)
{
    if (fb == NULL)                     return ESP_ERR_INVALID_ARG;
    if (s == NULL)  return ESP_ERR_INVALID_ARG;

    esp_err_t ret;
    while (*s) { 
        ret = draw_char(fb, x, y, *s++);
        if (ret != ESP_OK) return ret;
        x += 6;
    }

    return ESP_OK;
}

esp_err_t draw_symbol(uint8_t *fb, int x, int y, uint8_t sym_idx)
{
    if (fb == NULL)                         return ESP_ERR_INVALID_ARG;
    if (sym_idx >= SYMBOLS_COUNT)           return ESP_ERR_INVALID_ARG;

    esp_err_t ret;
    for (uint8_t i = 0U; i < 5U; i++)
    {
        for (uint8_t j = 0U; j < 8U; j++)
        {
            if (SYMBOLS[sym_idx][i] & (1U << j))
            {
                ret = draw_pixel(fb, x + i, y + j);
                if (ret != ESP_OK) return ret;
            }
        }
    }
    return ESP_OK;
}


esp_err_t draw_line(uint8_t *fb, int x1, int y1, int x2, int y2)
{
    if (fb == NULL) return ESP_ERR_INVALID_ARG;

    int dx  =  abs(x2 - x1);
    int dy  = -abs(y2 - y1);
    int sx  = (x1 < x2) ? 1 : -1;
    int sy  = (y1 < y2) ? 1 : -1;
    int err = dx + dy;
    esp_err_t ret;

    while (1)
    {
        ret = draw_pixel(fb, x1, y1);
        if (ret != ESP_OK) return ret;
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
    return ESP_OK;
}

esp_err_t draw_panel(uint8_t *fb, uint8_t wifi_status, uint8_t temp, uint8_t humidity)
{
    if (fb == NULL) return ESP_ERR_INVALID_ARG;

    esp_err_t ret;

    if (humidity < 30U)
        ret = draw_symbol(fb, 0, 0, SYM_SUN);
    else if (humidity < 70U)
        ret = draw_symbol(fb, 0, 0, SYM_CLOUD);
    else
        ret = draw_symbol(fb, 0, 0, SYM_RAIN);
    if (ret != ESP_OK) return ret;

    ret = draw_char(fb, 6,  0, (char)(temp / 10U) + '0');
    if (ret != ESP_OK) return ret;
    ret = draw_char(fb, 12, 0, (char)(temp % 10U) + '0');
    if (ret != ESP_OK) return ret;
    ret = draw_symbol(fb, 18, 0, SYM_DEG);
    if (ret != ESP_OK) return ret;
    ret = draw_char(fb, 24, 0, 'C');
    if (ret != ESP_OK) return ret;
    ret = draw_symbol(fb, H_RES - 6,  0, SYM_ANTENNA);
    if (ret != ESP_OK) return ret;
    ret = draw_symbol(fb, H_RES - 12, 0, wifi_status);
    if (ret != ESP_OK) return ret;
    ret = draw_line(fb, 0, 8, H_RES, 8);
    if (ret != ESP_OK) return ret;

    return ESP_OK;
}