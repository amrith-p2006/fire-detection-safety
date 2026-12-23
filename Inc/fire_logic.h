#ifndef FIRE_LOGIC_H
#define FIRE_LOGIC_H

#include <stdbool.h>
#include<stdint.h>

/* Call once at startup to reset internal confirm-sample counters. */
void fire_logic_init(void);

/* Feed the latest sensor readings in. Returns true if a fire condition
 * is CONFIRMED (i.e. threshold exceeded for FIRE_CONFIRM_SAMPLES in a row).
 * Call this once per main loop iteration.
 */
bool fire_logic_update(uint16_t smoke_raw, int16_t temp_c);

#endif /* FIRE_LOGIC_H */
