Reference wiring only; not a native KiCad schematic or PCB.

| Ref | Connection | Notes |
|---|---|---|
| U1 | Raspberry Pi Pico | RP2040 board; USB powers board |
| U2 | Linear analog Hall sensor, 3.3-V-compatible exact variant | VDD=3V3, GND=GND, VOUT=GP26/ADC0; verify pin order |
| C1 | 100 nF ceramic | U2 VDD to GND, placed close |
| J1 | Encoder A/B/common | GP14, GP15, GND; contacts to ground, internal pullups |
| SW1 | Mark button | GP2 to GND, internal pullup; active low |

Pico ADC pins are 3.3-V domain. U2 output must be verified to remain within 0–3.3 V under all conditions. Never connect 5 V to ADC. Sensor exact part/package must be confirmed before assembly.
