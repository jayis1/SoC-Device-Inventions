# Kite Tension electrical netlist (reference only)

This is a pin-level netlist specification, not a native KiCad schematic or checked PCB.

| Ref | Pin | Net |
|---|---|---|
| U1 Pico | GP2 | HX_DOUT |
| U1 Pico | GP3 | HX_SCK |
| U1 Pico | GP4 | I2C0_SDA |
| U1 Pico | GP5 | I2C0_SCL |
| U1 Pico | GP15 | BUZZER_CTL |
| U1 Pico | GP14 | BUTTON_TARE (reserved; switch to GND, internal pull-up) |
| U1 Pico | 3V3(OUT) | LOGIC_3V3 |
| U1 Pico | GND | GND |
| U1 Pico | VSYS | USB_5V |
| U2 HX711 | DOUT | HX_DOUT |
| U2 HX711 | SCK | HX_SCK |
| U2 HX711 | VCC | LOGIC_3V3 |
| U2 HX711 | GND | GND |
| U2 HX711 | E+/E-/A+/A- | Four-wire bridge load cell (verify module labeling) |
| U3 SSD1306 | SDA/SCL | I2C0_SDA / I2C0_SCL |
| U3 SSD1306 | VCC/GND | LOGIC_3V3 / GND |
| Q1 2N3904 | emitter | GND |
| Q1 2N3904 | base | GP15 through R1 1 kΩ |
| Q1 2N3904 | collector | BZ1 negative |
| BZ1 positive | — | LOGIC_3V3 |

Use a module explicitly compatible with 3.3 V logic and excitation; breakout-board variants differ. Place local decoupling at the modules per their datasheets. Verify actual Pico board pin numbering and module pin labels before wiring. Do not connect HX711 5 V logic outputs to Pico GPIO.
