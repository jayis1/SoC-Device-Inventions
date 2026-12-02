Reference wiring/netlist; this is not a KiCad schematic capture.

Power: Pico USB VBUS -> onboard regulator -> 3V3; Pico GND common. C1 100 nF from 3V3 to GND at U1; C2 100 nF from 3V3 to GND at U2.
U1 MAX31855KASA+: VCC=3V3, GND=GND, SCK=GP18 (Pico physical pin 24), SO=GP16 (pin 21), CS=GP17 (pin 22), T+=J1+, T-=J1-.
U2 MAX31855KASA+: VCC=3V3, GND=GND, SCK=GP18 (pin 24), SO=GP16 (pin 21), CS=GP15 (pin 20), T+=J2+, T-=J2-.
J1,J2 are polarized K-type thermocouple mini-connectors; mark polarity on board. Probe ground reference must not be connected to an energized or mains-powered object. GP18/16 map to SPI0 SCK/RX; MOSI is unused. MAX31855 outputs serial data only; inactive converters tri-state SO.

Pico header references are Raspberry Pi Pico board pin numbers; use a Pico module, not bare RP2040. Place each decoupler adjacent to its converter. Keep thermocouple input routing short and separated from digital clocks. Verify the exact converter variant and probe connector polarity against current datasheets before fabrication. No PCB layout or electrical-rule check is supplied.
