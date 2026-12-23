#include <config.h>
#include <fire_logic.h>

#include <stdint.h>

static uint8_t consecutive_hits = 0;

void fire_logic_init(void)
{
    consecutive_hits = 0;
}

bool fire_logic_update(uint16_t smoke_raw, int16_t temp_c)
{
    bool over_threshold = (smoke_raw >= SMOKE_THRESHOLD) && (temp_c >= TEMP_THRESHOLD_C);

    if (over_threshold)
    {
        if (consecutive_hits < FIRE_CONFIRM_SAMPLES)
        {
            consecutive_hits++;
        }
    }
    else
    {
        consecutive_hits = 0;
    }

    return (consecutive_hits >= FIRE_CONFIRM_SAMPLES);
}
