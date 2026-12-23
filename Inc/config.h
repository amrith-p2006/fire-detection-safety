#ifndef CONFIG_H
#define CONFIG_H

/* ==========================================================================
 * config.h — central place for pin assignments, thresholds, and constants.
 * Fill in the TODOs once hardware/pinout is confirmed on the FRDM-MCXN236.
 * ==========================================================================
 */

/* ---------------- GPIO: LED + Buzzer ---------------- */
#define LED_ALARM_PORT      0   /* TODO: confirm PORT instance */
#define LED_ALARM_PIN       0   /* TODO: confirm pin number */

#define BUZZER_PORT         0   /* TODO: confirm PORT instance */
#define BUZZER_PIN          0   /* TODO: confirm pin number, PWM-capable if using tone patterns */

/* ---------------- ADC: Smoke + Temp sensors ---------------- */
#define ADC_SMOKE_CHANNEL   0   /* TODO: confirm ADC channel / pin */
#define ADC_TEMP_CHANNEL    1   /* TODO: confirm ADC channel / pin */

/* Thresholds — placeholder values, MUST be recalibrated with real sensors */
#define SMOKE_THRESHOLD     800   /* raw ADC counts, 12-bit assumed */
#define TEMP_THRESHOLD_C    40     /* degrees Celsius */

/* Require N consecutive samples above threshold before triggering,
 * to reduce false positives from noise. */
#define FIRE_CONFIRM_SAMPLES 3

/* ---------------- UART: GSM module ---------------- */
#define GSM_UART_INSTANCE   1   /* e.g. LPUART1 — TODO: confirm */
#define GSM_BAUD_RATE       9600
#define GSM_ALERT_NUMBER    "+917907355871"  /* TODO: set real number */

/* ---------------- UART: GPS module ---------------- */
#define GPS_UART_INSTANCE   2   /* e.g. LPUART2 — TODO: confirm */
#define GPS_BAUD_RATE       9600

/* ---------------- General ---------------- */
#define MAIN_LOOP_DELAY_MS  500

#endif /* CONFIG_H */
