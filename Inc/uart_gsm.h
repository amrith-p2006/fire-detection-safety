#ifndef UART_GSM_H
#define UART_GSM_H

#include <stdbool.h>

/* Call once at startup to configure the LPUART instance used for the GSM module. */
void gsm_init(void);

/* Sends "AT" and checks for "OK" response — basic module presence check. */
bool gsm_check_ready(void);

/* Puts module into SMS text mode (AT+CMGF=1). Call once after gsm_init. */
bool gsm_set_text_mode(void);

/* Sends an SMS with the given message body to the configured alert number. */
bool gsm_send_sms(const char *message);

#endif /* UART_GSM_H */
