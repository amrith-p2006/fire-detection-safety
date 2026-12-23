#ifndef GPIO_ALARM_H
#define GPIO_ALARM_H

#include <stdbool.h>

void gpio_alarm_init(void);
void led_set(bool on);
void buzzer_set(bool on);
void alarm_trigger(bool active);

#endif /* GPIO_ALARM_H */
