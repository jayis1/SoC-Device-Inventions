# Connectivity record (not a KiCad schematic)

| Ref | Part | Pin/net | Connection |
|---|---|---|---|
| J1 | Raspberry Pi Pico | VSYS | USB 5 V from onboard connector |
| J1 | Pico | 3V3(OUT) | R1, U1 VDD, C1, probe pull-up |
| J1 | Pico | GND | sensor return, U1 GND, C1 |
| R1 | 100 kΩ | 1 | 3V3 |
| R1 | 100 kΩ | 2 | SENSE (ADC0/GP26) |
| J2 | electrode comb | A | SENSE |
| J2 | electrode comb | B | GND |
| C1 | 100 nF | 1/2 | SENSE/GND |
| U1 | DS18B20 | VDD/GND/DQ | 3V3/GND/PROBE_DQ |
| R2 | 4.7 kΩ | 1/2 | 3V3/PROBE_DQ |
| J3 | probe connector | 1/2/3 | 3V3/GND/PROBE_DQ |

Pico GP26 is RP2040 ADC0 (pad 31); GP16 is digital data (pad 21). Use a 3.3 V DS18B20 connection; the probe cable must not connect to building wiring. Provide 100 nF close to the probe connector. All exposed sensor contacts are low-voltage SELV references derived from USB. This is a netlist record only: no footprint assignment, PCB, KiCad ERC, or fabrication validation exists.
