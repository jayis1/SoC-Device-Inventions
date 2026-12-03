# Connectivity reference (not a KiCad schematic)

```text
J1 USB -> Raspberry Pi Pico U1 USB connector (5 V input and USB data)
U1 3V3(OUT) pin 36 -> RV1 high terminal; C1 100 nF -> GND
RV1 low terminal -> GND
RV1 wiper -> U1 GP26 / ADC0 pin 31
SW1 normally-open -> U1 GP15 pin 20 and GND (firmware internal pull-up)
U1 GP14 pin 19 -> R1 1 kΩ -> D1 anode; D1 cathode -> GND
U1 GND pin 33 -> common GND

J2 sensor: 1=3V3, 2=GP26/wiper, 3=GND
J3 capture button: 1=GP15, 2=GND
```

Place C1 close to J2. All external signals are limited to the Pico 0–3.3 V domain. Do not populate a second power source. Confirm Pico pin numbering from the official hardware design documentation before layout. A native KiCad schematic, symbols/footprints, PCB, and ERC report remain to be produced.
