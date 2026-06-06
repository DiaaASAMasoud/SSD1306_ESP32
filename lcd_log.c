#include"lcd_log.h"

esp_err_t lcd_log(const char *msg)
{
    if (msg == NULL) return ESP_ERR_INVALID_ARG;

    static uint16_t counter = 0U;
    char buff[25];
    size_t len = strlen(msg);
    size_t offset = 0U;
    uint8_t first = 1U;

    do {
        if (first)
        {
            snprintf(buff, sizeof(buff), "[%03d]%.17s", counter % 1000U, msg + offset);
            first = 0U;
        }
        else
        {
            snprintf(buff, sizeof(buff), "    %.20s", msg + offset);
        }

        if (xQueueSend(LCDQueue, buff, (TickType_t)0) != pdTRUE)
            return ESP_ERR_NO_MEM;

        offset += 18U;

    } while (offset < len);

    counter++;
    return ESP_OK;
}

static QueueHandle_t LCDQueue = NULL;

esp_err_t lcd_log_init(uint8_t queue_size)
{
    LCDQueue = xQueueCreate(queue_size, LCD_LINE_LEN);
    if (LCDQueue == NULL) return ESP_ERR_NO_MEM;
    return ESP_OK;
}

QueueHandle_t lcd_log_get_queue(void)
{
    return LCDQueue;
}