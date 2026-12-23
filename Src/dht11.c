#include "dht11.h"
#include "main.h"
#include "dwt_delay.h"

#define DHT11_PORT GPIOB
#define DHT11_PIN  GPIO_PIN_1
#define TIMEOUT_US 0xFFFF

static int last_error = 0;
static uint16_t last_bit_times[8]; /* first 8 bits only, for diagnostics */

static inline GPIO_PinState line_state(void)
{
    return HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN);
}

static uint16_t measure_pulse(GPIO_PinState level, uint16_t max_us)
{
    uint16_t start = timer_now_us();
    while (line_state() == level)
    {
        if ((uint16_t)(timer_now_us() - start) > max_us)
        {
            return TIMEOUT_US;
        }
    }
    return (uint16_t)(timer_now_us() - start);
}

void dht11_init(void)
{
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    HAL_Delay(1000);
}

bool dht11_read(dht11_data_t *out)
{
    uint8_t data[5] = {0};
    int err = 0;

    out->humidity = 0;
    out->temperature_c = 0;

    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

    __disable_irq();

    if (measure_pulse(GPIO_PIN_SET, 100) == TIMEOUT_US)        err = 1;
    else if (measure_pulse(GPIO_PIN_RESET, 120) == TIMEOUT_US) err = 2;
    else if (measure_pulse(GPIO_PIN_SET, 120) == TIMEOUT_US)   err = 3;
    else
    {
        for (int i = 0; i < 40; i++)
        {
            if (measure_pulse(GPIO_PIN_RESET, 100) == TIMEOUT_US) { err = 4; break; }

            uint16_t high_us = measure_pulse(GPIO_PIN_SET, 120);
            if (i < 8) { last_bit_times[i] = high_us; }
            if (high_us == TIMEOUT_US) { err = 5; break; }

            data[i / 8] <<= 1;
            if (high_us > 45)
            {
                data[i / 8] |= 1;
            }
        }
    }

    __enable_irq();

    if (err == 0)
    {
        uint8_t sum = data[0] + data[1] + data[2] + data[3];
        if (sum != data[4])      err = 6;
        else if (data[0] == 0)   err = 7;
    }

    last_error = err;
    if (err != 0)
    {
        return false;
    }

    out->humidity = (int8_t)data[0];
    out->temperature_c = (int8_t)data[2];
    return true;
}

int dht11_last_error(void)
{
    return last_error;
}

bool dht11_read_retry(dht11_data_t *out, int max_attempts)
{
    for (int attempt = 0; attempt < max_attempts; attempt++)
    {
        if (dht11_read(out))
        {
            return true;
        }
        HAL_Delay(100);
    }
    return false;
}

uint16_t dht11_debug_bit_time(int index)
{
    if (index < 0 || index > 7) return 0;
    return last_bit_times[index];
}
