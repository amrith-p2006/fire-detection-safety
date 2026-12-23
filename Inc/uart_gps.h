#ifndef UART_GPS_H
#define UART_GPS_H

#include <stdbool.h>

typedef struct {
    double latitude;
    double longitude;
    bool   fix_valid;
} gps_fix_t;

/* Call once at startup to configure the LPUART instance used for the GPS module. */
void gps_init(void);

/* Reads and parses one NMEA sentence (e.g. $GPGGA) if available.
 * Returns true and fills 'out' if a valid fix was parsed.
 */
bool gps_get_fix(gps_fix_t *out);

/* Parses a raw NMEA $GPGGA sentence string directly.
 * Exposed separately so it can be unit-tested with sample strings
 * BEFORE any real GPS hardware is connected.
 */
bool gps_parse_gpgga(const char *sentence, gps_fix_t *out);

#endif /* UART_GPS_H */
