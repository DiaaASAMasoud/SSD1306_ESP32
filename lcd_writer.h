#ifndef LCD_WRITER_H
#define LCD_WRITER_H

#include <stdint.h>
#include <stdlib.h>
#include "lcd_writer_font.h"


#define H_RES 128
#define V_RES 64
#define LCD_LINE_LEN 25U


esp_err_t  draw_pixel(uint8_t *fb, int x, int y);
esp_err_t  draw_char(uint8_t *fb, int x, int y, char c);
esp_err_t  draw_string(uint8_t *fb, int x, int y, const char *s);
esp_err_t  draw_symbol(uint8_t *fb, int x, int y, uint8_t sym_idx);
esp_err_t  draw_line(uint8_t *fb, int x1, int y1,int x2, int y2);
esp_err_t  draw_panel(uint8_t *fb,uint8_t wifi_status,uint8_t temp, uint8_t humidity);


#endif // LCD_WRITER_H