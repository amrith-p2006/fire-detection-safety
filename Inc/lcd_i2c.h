#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>

/* Change this if your module uses a different address (0x27 is most common,
 * 0x3F is the other frequent one). If the LCD doesn't respond, try 0x3F.
 */
#define LCD_I2C_ADDR (0x3F << 1)  /* HAL expects address already shifted left by 1 */

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print(const char *str);

#endif /* LCD_I2C_H */
