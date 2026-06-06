#ifndef LCD_LOG_H
#define LCD_LOG_H


#include "lcd_writer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_err.h"
#include <string.h>


esp_err_t lcd_log_init(uint8_t queue_size);
esp_err_t lcd_log(const char *msg);
QueueHandle_t lcd_log_get_queue(void);



#endif /* LCD_LOG_H */
