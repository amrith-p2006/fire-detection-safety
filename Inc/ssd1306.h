#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_display(void);
void ssd1306_set_cursor(uint8_t line, uint8_t col); /* line 0-7, col 0-20 */
void ssd1306_print(const char *str);

#endif /* SSD1306_H */
