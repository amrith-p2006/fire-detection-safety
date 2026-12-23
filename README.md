# STM32 Fire Detection and Safety Alert System

A college microcontroller project built around the **STM32F103C8T6 Blue Pill**. The firmware monitors smoke with an MQ-2 sensor and temperature/humidity with a DHT11, displays live readings on an SSD1306 OLED, and activates LED and buzzer alarms when its fire-detection logic confirms an alarm. It also includes SIM800L GSM and NEO-6M GPS code to send an SMS alert with coordinates when a fix is available.

> **Hardware status:** The smoke sensor, DHT11, buzzer, LEDs, and OLED have been tested together. The SIM800L SMS path and an outdoor GPS fix still need verification with the real modules and suitable power/antenna conditions. This is an educational prototype, not a certified fire alarm or life-safety device.

## Features

- MQ-2 smoke/gas level sampling through the STM32 ADC.
- DHT11 temperature and humidity reading with retry support.
- Consecutive-sample fire confirmation to reduce false alarms from noisy readings.
- Onboard Blue Pill LED, external LED output, and buzzer alarm.
- Live smoke, temperature, humidity, and status display on a 128×64 SSD1306 OLED.
- GSM SMS alert using SIM800L, with GPS coordinates from NEO-6M when a valid fix is available.
- Fallback SMS text when GPS location is unavailable.

## Components

| Component | Requirement / use |
|---|---|
| STM32F103C8T6 Blue Pill | Main controller |
| ST-Link V2 compatible programmer | SWD programming; STM32CubeProgrammer can be used if IDE flashing fails |
| MQ-2 sensor module | Analog smoke/gas output to ADC |
| DHT11 sensor or module | Digital temperature/humidity sensor; ensure DATA has a pull-up (onboard module may include one) |
| SSD1306 128×64 I²C OLED | Display; this project uses address `0x3C` |
| 3-pin active buzzer module | Local audible alert; the used module is active-LOW |
| External LED and 220–330 Ω series resistor | Additional visible alarm on PA8 |
| SIM800L GSM module and active SIM | SMS alerts; real module testing is still pending |
| Separate SIM800L supply | For a bare SIM800L, regulated around 4.0 V and capable of short current bursts up to 2 A; verify your breakout board’s input requirements |
| 1000–2200 µF low-ESR capacitor | Place close to SIM800L VBAT/GND to help reduce transmit-burst supply dips |
| NEO-6M GPS module and antenna | Location data; allow a clear sky view for a reliable fix |
| Breadboard and jumper wires | Wiring and prototyping |

## Pinout

The assignments below reflect the current project source and CubeMX configuration.

| Module / signal | Blue Pill pin | Peripheral / configuration | Wiring notes |
|---|---|---|---|
| MQ-2 AOUT | `PA0` | `ADC1_IN0` | Analog input. Keep the signal at or below the STM32 pin’s 3.3 V limit. |
| DHT11 DATA | `PB1` | GPIO, open-drain with pull-up | Single-wire interface; TIM2 is used for microsecond timing. |
| Buzzer signal | `PB0` | GPIO output | Active-LOW module: LOW sounds, HIGH is off. |
| Onboard LED | `PC13` | GPIO output | Blue Pill LED is active-LOW: LOW on, HIGH off. |
| External LED | `PA8` | GPIO push-pull output | Connect PA8 through a 220–330 Ω resistor to LED anode; LED cathode to GND. Firmware sets PA8 HIGH during alarm. |
| OLED SCL | `PB8` | Remapped `I2C1_SCL` | I²C1 is remapped from the default PB6/PB7 pins. |
| OLED SDA | `PB9` | Remapped `I2C1_SDA` | OLED address is `0x3C`. |
| SIM800L TXD | `PA10` | `USART1_RX`, 9600 baud | Module TX connects to MCU RX. |
| SIM800L RXD | `PA9` | `USART1_TX`, 9600 baud | MCU TX connects to module RX. Check the breakout’s UART voltage compatibility. |
| NEO-6M TX | `PA3` | `USART2_RX`, 9600 baud | GPS TX connects to MCU RX. |
| NEO-6M RX | `PA2` | `USART2_TX`, 9600 baud | MCU TX connects to GPS RX. |
| ST-Link SWDIO | `PA13` | SWD | Programmer data line. |
| ST-Link SWCLK | `PA14` | SWD | Programmer clock line. |
| All boards/modules | `GND` | Common ground | Required for UART signal reference; SIM800L supply ground must join Blue Pill ground. |

### Power and wiring notes

- Do not power a **bare SIM800L** from the Blue Pill 3.3 V rail. SIM800L VBAT is typically specified for 3.4–4.4 V, with about 4.0 V recommended, and transmit bursts may draw up to 2 A. Use a suitable battery or regulated high-current supply. Some breakout boards accept 5 V through onboard regulation; check the exact board before applying power.
- Keep the SIM800L power leads short and adequately sized. Add local bulk capacitance across VBAT and GND. Share GND between the GSM supply and the Blue Pill.
- MQ-2 heater current is significant. If the board or OLED becomes unstable when modules are connected, power the sensor rail appropriately and keep grounds common. Do not allow the MQ-2 analog output to exceed the MCU input limit.
- Avoid relying on pin labels alone for UART level compatibility; SIM800L breakout variants differ.

## Firmware behavior

On startup, the firmware initializes GPIO, ADC1, USART1, USART2, TIM2, and I²C1. It starts TIM2 for DHT11 timing and performs a short LED/buzzer startup indication. During the main loop it reads the MQ-2, attempts a retry-wrapped DHT11 read, runs the fire confirmation logic, updates the alarms and OLED, then attempts one GPS/SMS alert per confirmed fire event. The alert-sent state resets after the fire condition clears.

Current source settings include an 8 MHz internal HSI clock without PLL, a smoke threshold of 800 raw ADC counts in `Inc/config.h`, a temperature threshold of 40 °C, and three consecutive samples for fire confirmation. Calibrate thresholds with the actual sensor and environment before relying on the readings. The DHT11 has limited temperature range and accuracy.

## Project files

- `Src/main.c` — peripheral setup, sensor polling, alarm behavior, OLED, and GSM/GPS integration.
- `Src/fire_logic.c`, `Inc/fire_logic.h` — fire threshold/debounce logic.
- `Src/dht11.c`, `Inc/dht11.h` — DHT11 driver and retry wrapper.
- `Inc/dwt_delay.h` — TIM2-based microsecond delay helper.
- `Src/ssd1306.c`, `Inc/ssd1306.h` — OLED driver and compact font.
- `Src/uart_gsm.c`, `Inc/uart_gsm.h` — SIM800L AT-command and SMS functions.
- `Src/uart_gps.c`, `Inc/uart_gps.h` — NMEA GPS parsing and fix functions.
- `Inc/config.h` — thresholds and GSM/GPS settings. Keep personal alert numbers private and replace them with your own local configuration before publishing code.
- `Fire detection safety second.ioc` — STM32CubeMX project configuration.

## Build and flash

1. Open the project in STM32CubeIDE.
2. Build the project for the STM32F103C8T6 target.
3. Connect the ST-Link to SWDIO, SWCLK, GND, and the appropriate target reference/power arrangement.
4. Flash with STM32CubeIDE or STM32CubeProgrammer. If using the BOOT0 workaround with a clone, set BOOT0 high only for programming, then return it low and reset to run the application.

TIM2 must be started in `main.c` after `MX_TIM2_Init()` for DHT11 timing:

```c
MX_TIM2_Init();
HAL_TIM_Base_Start(&htim2);
```

Keep custom code inside CubeMX `USER CODE BEGIN` / `USER CODE END` blocks so it survives code regeneration. The project currently uses the I²C1 remap to PB8/PB9; preserve that configuration when regenerating.

## Remaining verification

- Test SIM800L registration and SMS delivery with a suitable SIM and dedicated power source.
- Obtain and verify a real NEO-6M fix outdoors.
- Recheck sensor thresholds and document calibration / warm-up conditions.
- Finish enclosure, wiring organization, and demonstration preparation.

## License

No project license is specified yet. Add a license file if you want others to have explicit reuse and redistribution rights.
