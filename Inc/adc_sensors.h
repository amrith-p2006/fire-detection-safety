#ifndef ADC_SENSORS_H
#define ADC_SENSORS_H

#include <stdint.h>

void adc_sensors_init(void);
uint16_t adc_read_smoke(void);
int16_t adc_read_temp_c(void);

/* Test helpers */
void adc_sim_set_smoke(uint16_t value);
void adc_sim_set_temp(int16_t value);

#endif /* ADC_SENSORS_H */
