# Hinge Index netlist reference (Rev A)

This is a wiring/netlist specification, not a native KiCad schematic or fabrication-ready design.

| Net | Endpoints |
|---|---|
| USB_VBUS | Pico USB connector VBUS; power input only |
| +3V3 | Pico pin 36 (3V3 OUT), AS5600 breakout VCC, top of 4.7 kΩ SDA/SCL pull-ups if breakout has none |
| GND | Pico pins 3/8/13/18/23/28/33/38/40; sensor GND; button return; LED cathode |
| I2C0_SDA | Pico pin 6 / GP4, AS5600 SDA, 4.7 kΩ to +3V3 |
| I2C0_SCL | Pico pin 7 / GP5, AS5600 SCL, 4.7 kΩ to +3V3 |
| RUN_N | Pico pin 19 / GP14, momentary normally-open switch to GND; firmware internal pull-up |
| LED_DRV | Pico pin 20 / GP15 through 1 kΩ to LED anode; LED cathode to GND |
| SENSOR_DECOUPLE | 100 nF ceramic between sensor VCC and GND at breakout connector (omit if breakout already provides local decoupling) |

Connector J1 (sensor): pin 1 +3V3, 2 GND, 3 SDA, 4 SCL. Connector J2 (button): pin 1 GP14, pin 2 GND. Pico pin numbering is module physical numbering. Do not feed USB_VBUS to the sensor rail. Breakout-specific pull-ups and bypass capacitor must be inspected to avoid duplicate pull-up loading.
