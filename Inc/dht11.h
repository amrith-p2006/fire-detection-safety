#ifndef DHT11_H
#define DHT11_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int8_t humidity;
    int8_t temperature_c;
} dht11_data_t;

void dht11_init(void);
bool dht11_read(dht11_data_t *out);
int  dht11_last_error(void);
uint16_t dht11_debug_bit_time(int index);
bool dht11_read_retry(dht11_data_t *out, int max_attempts);
#endif /* DHT11_H */
