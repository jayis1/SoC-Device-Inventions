# Condense Clip

USB-powered, offline window-surface condensation onset logger for building-maintenance checks. A small clip holds an interdigitated copper sensor against the room-side glass; the RP2040 samples its resistance proxy and a DS18B20 contact temperature probe, then emits timestamped wet/dry transitions over USB CDC. It detects local surface wetting, not room humidity, mold, or water ingress behind the frame.

## Status and scope

Design reference; no physical prototype, calibration, or hardware validation. Firmware core host-buildable; no Pico SDK target project or PCB layout is included. Schematic directory contains a pin/netlist design record rather than a KiCad drawing. Measurements are qualitative until calibrated against the actual window and contamination conditions.

## Purpose and difference

For window installers and occupants investigating when/where interior glazing first becomes wet. Unlike room-level humidity monitors or whole-building mold-risk mappers, this device records local surface temperature and direct conductive wetting at a removable glass contact. USB-only operation avoids batteries, radios, and mains wiring.

Target: log wet onset and dry recovery within 2 seconds of the electrode state crossing its calibrated threshold; temperature samples are reported at 1 Hz. These are design targets, not measured results.

## Architecture

`USB 5 V → Raspberry Pi Pico (RP2040) → GP26/ADC0 divider ← interdigitated sensor; GP16/1-Wire ↔ DS18B20; USB CDC → JSONL`.

The sensor is a low-voltage divider: Pico 3V3 → 100 kΩ fixed resistor → ADC0 / electrode → GND, with 100 nF from ADC0 to GND. Wetting lowers electrode resistance and changes ADC voltage. The high-impedance divider limits electrode current to at most 33 µA at 3.3 V. GP16 is pulled up to 3V3 by 4.7 kΩ for the DS18B20 data line. Use a genuine 3.3 V-compatible sensor and keep all exposed conductors isolated from USB shield and external wiring. The Pico is USB powered; no battery, charger, heater, or actuator.

### Pin assignments

| Function | Pico signal | GPIO / RP2040 pad | Notes |
|---|---|---|---|
| electrode divider midpoint | ADC0 | GP26 / 31 | 0–3.3 V only |
| DS18B20 data | 1-Wire | GP16 / 21 | 4.7 kΩ pull-up to 3V3 |
| USB CDC | onboard USB | — | data and power |
| SWD | SWDIO/SWCLK | — | debug/programming |
| 3V3, GND | board rails | pads 36, 38 | sensor only |

GP26 is ADC0 and GP16 supports digital GPIO; neither is a boot-strapping pin. Preserve Pico SWD access. Never apply 5 V to a GPIO. DS18B20 parasite-power mode is not used.

### Power estimate

USB 5 V powers Pico; onboard regulator supplies 3V3. Budget 20–40 mA for Pico plus under 1 mA for the sensor divider and probe (design estimate); use a compliant USB source rated at least 100 mA. Sensor drive remains continuous in this reference firmware; power is not isolated between samples.

## Firmware and use

`firmware/src/condense_clip.c` is a portable C11 threshold/hysteresis event core. Call `cc_sample(adc, temperature_centi_c, probe_valid, now_ms, &event)` at 1 Hz after acquiring ADC and DS18B20 readings. Adapt the returned event to USB CDC JSONL. It waits for three consecutive wet/dry samples before changing state and reports invalid probe data without claiming a temperature. The absolute ADC threshold is installation-specific; calibrate dry and deliberately damp sensor states first and select a threshold between them. Do not scrape conductive traces against glass; use a removable inert silicone pad and avoid metal frame contact.

Example records: `{"event":"wet","ms":12000,"temp_centi_c":1834}`; `{"event":"dry","ms":45000,"temp_centi_c":1940}`; `{"event":"probe_error","ms":46000}`.

## Build and verification

Host-check the core: `cc -std=c11 -Wall -Wextra -Werror -I firmware/include -fsyntax-only firmware/src/condense_clip.c`. Run tests with `cc -std=c11 -Wall -Wextra -Werror -I firmware/include firmware/src/condense_clip.c firmware/test_core.c -o /tmp/condense-clip-test && /tmp/condense-clip-test`. No ESP-IDF `sdkconfig` applies; firmware needs a Pico SDK board adapter for deployment. Electrical design and threshold behavior remain unverified on hardware.

## Contents

- `schematic/netlist.md` — pin-level connectivity and electrical notes
- `hardware/BOM.csv` — reference parts and quantities
- `docs/ASSEMBLY.md` — build and calibration procedure
- `docs/API.md` — portable core contract
- `scripts/check_bom.py` — dependency-free BOM sanity check
